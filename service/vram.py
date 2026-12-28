# Memoire video rendue au jeu quand personne ne parle.
#
# Whisper et Qwen gardaient 4,4 Go de la carte pendant toute la partie, meme muets. Charges avant le jeu, ces 4,4 Go ne
# lui revenaient jamais : il manquait de place et tombait a quelques images par seconde.
#
# Ici, les poids d'un modele vivent dans une plage d'adresses reservee (cuMemAddressReserve). Pour dormir, la memoire
# physique est rendue mais les adresses restent reservees ; au reveil, de la memoire neuve est remise aux memes adresses
# et les poids y sont recopies depuis la memoire vive. Les graphes CUDA de Qwen, qui contiennent ces adresses, restent
# donc valables : rien a preparer de nouveau.
import ctypes
import threading
import time

import torch

DEVICE_PINNED, ON_DEVICE, READ_WRITE = 1, 1, 3
ALIGN = 512


class _Location(ctypes.Structure):
    _fields_ = [("type", ctypes.c_int), ("id", ctypes.c_int)]


class _AllocationProp(ctypes.Structure):  # CUmemAllocationProp
    _fields_ = [("type", ctypes.c_int), ("handle_types", ctypes.c_int), ("location", _Location),
                ("win32_meta", ctypes.c_void_p), ("compression", ctypes.c_ubyte), ("rdma", ctypes.c_ubyte),
                ("usage", ctypes.c_ushort), ("reserved", ctypes.c_ubyte * 4)]


class _AccessDesc(ctypes.Structure):  # CUmemAccessDesc
    _fields_ = [("location", _Location), ("flags", ctypes.c_int)]


u64, size_t = ctypes.c_uint64, ctypes.c_size_t
_cuda = None


def _call(name, *args):
    global _cuda
    if _cuda is None:
        _cuda = ctypes.WinDLL("nvcuda.dll")
    err = getattr(_cuda, name)(*args)
    if err:
        raise RuntimeError(f"{name} : erreur CUDA {err}")


class Parked:
    """Poids des modules donnes, que sleep() enleve de la carte et que wake() y remet. A appeler sous le verrou GPU."""
    CHUNK = 128 << 20

    def __init__(self, modules):
        self.awake, self.maps = True, []
        tensors = {}
        for m in modules:
            for t in list(m.parameters()) + list(m.buffers()):
                if t.is_cuda and t.numel():
                    tensors[id(t)] = t
        places, total = {}, 0  # un stockage partage par plusieurs tenseurs n'est range qu'une fois
        for t in tensors.values():
            st = t.untyped_storage()
            if st.data_ptr() not in places:
                places[st.data_ptr()] = (total, st)
                total += (st.nbytes() + ALIGN - 1) // ALIGN * ALIGN
        torch.cuda.synchronize()
        prop = self._prop()
        step = size_t()
        _call("cuMemGetAllocationGranularity", ctypes.byref(step), ctypes.byref(prop), 0)
        self.size = (total + step.value - 1) // step.value * step.value
        self.chunk = max(self.CHUNK // step.value, 1) * step.value
        self.base = u64()
        _call("cuMemAddressReserve", ctypes.byref(self.base), size_t(self.size), size_t(0), u64(0), ctypes.c_ulonglong(0))
        self.ram = torch.empty(self.size, dtype=torch.uint8)  # memoire vive ordinaire : Windows reste libre de la ranger
        where = [(t, places[t.untyped_storage().data_ptr()][0] + t.storage_offset() * t.element_size(), t.dtype, t.shape, t.stride())
                 for t in tensors.values()]
        for at, st in places.values():
            src = torch.empty(0, dtype=torch.uint8, device="cuda").set_(st, 0, (st.nbytes(),))
            self.ram[at:at + st.nbytes()].copy_(src)
        places.clear()
        del src, st
        for t in tensors.values():  # l'ancienne place est rendue avant de prendre la nouvelle
            t.data = torch.empty(0, dtype=t.dtype, device="cuda")
        torch.cuda.empty_cache()
        self._map()
        storage = torch._C._construct_storage_from_data_pointer(self.base.value, torch.device("cuda:0"), self.size)
        self.card = torch.empty(0, dtype=torch.uint8, device="cuda").set_(storage, 0, (self.size,))
        self.card.copy_(self.ram)
        for t, at, dtype, shape, stride in where:
            t.data = torch.empty(0, dtype=dtype, device="cuda").set_(storage, at // dtype.itemsize, shape, stride)
        torch.cuda.synchronize()

    @staticmethod
    def _prop():
        p = _AllocationProp()
        p.type, p.location.type, p.location.id = DEVICE_PINNED, ON_DEVICE, 0
        return p

    def _map(self):
        try:
            for at in range(0, self.size, self.chunk):
                n = min(self.chunk, self.size - at)
                h = u64()
                _call("cuMemCreate", ctypes.byref(h), size_t(n), ctypes.byref(self._prop()), ctypes.c_ulonglong(0))
                try:
                    _call("cuMemMap", u64(self.base.value + at), size_t(n), size_t(0), h, ctypes.c_ulonglong(0))
                except Exception:
                    _call("cuMemRelease", h)
                    raise
                self.maps.append((at, n, h))
            access = _AccessDesc(_Location(ON_DEVICE, 0), READ_WRITE)
            _call("cuMemSetAccess", self.base, size_t(self.size), ctypes.byref(access), size_t(1))
        except Exception:
            self._unmap()
            raise

    def _unmap(self):
        while self.maps:
            at, n, h = self.maps.pop()
            _call("cuMemUnmap", u64(self.base.value + at), size_t(n))
            _call("cuMemRelease", h)

    def sleep(self):
        if self.awake:
            torch.cuda.synchronize()
            self.awake = False
            self._unmap()

    def wake(self):
        if not self.awake:
            self._map()
            self.card.copy_(self.ram)
            torch.cuda.synchronize()
            self.awake = True


def rest_when_quiet(lock, models, quiet_s, log):
    """Fil de fond : rend la memoire des que rien n'a tourne sur la carte depuis quiet_s secondes."""
    def loop():
        while True:
            time.sleep(1)
            if not any(m.parked and m.parked.awake and time.time() - m.used > quiet_s for m in models):
                continue
            with lock:
                for m in models:
                    if m.parked and m.parked.awake and time.time() - m.used > quiet_s:
                        try:
                            m.parked.sleep()
                        except Exception:
                            log.exception("memoire video : mise au repos")
                torch.cuda.empty_cache()
    threading.Thread(target=loop, daemon=True).start()
