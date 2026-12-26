"""Makes src/voice_classes.inc: which voice class each of the game's own ped voices belongs to.

The table is in data.rpf (PSO at 0x1bd62000, member 76df96ed), as found by heavy-chassis (issue #1). It is sorted by voice hash.
Usage: py tools/gen_voice_classes.py [path to data.rpf]
"""
import pathlib
import struct
import sys
import zlib

OFFSET = 0x1BD62000
CLASSES = [0x900743E9, 0x7E280129, 0xEB76DBBF, 0xC6DCE8B5, 0xEF43EB37, 0xE3BE0CFC, 0x88065327, 0x25DD20AA, 0x034288C4, 0xE434C81A,
           0x5476436F, 0x9181B918, 0x7D441B46, 0xAE667644, 0x8284273A, 0xA16C3E7C, 0x30271424, 0xC03C19C1, 0x01D27A98, 0xB4E5FE07]

path = sys.argv[1] if len(sys.argv) > 1 else r"C:\jeu\jeu\data.rpf"
with open(path, "rb") as f:
    f.seek(OFFSET)
    pso = zlib.decompressobj().decompress(f.read(1 << 20))
assert pso[:4] == b"PSIN", "not the expected file: is this the data.rpf of 1.0.2.1?"
pairs, at = [], 0x30
while True:
    voice, cls = struct.unpack_from("<II", pso, at)
    if pairs and voice <= pairs[-1][0]:
        break
    pairs.append((voice, CLASSES.index(cls)))
    at += 8
assert len(pairs) == 2601, len(pairs)

lines = ["// Made by tools/gen_voice_classes.py from the game's data.rpf (1.0.2.1). Do not edit by hand.",
         "// The game's voices (hash, sorted) and their class (index in kVoiceClasses, src/gamevoice.inc).",
         "struct GameVoice { uint32_t hash; uint8_t cls; };", "static const GameVoice kGameVoices[] = {"]
for i in range(0, len(pairs), 8):
    lines.append("    " + " ".join("{0x%08X, %d}," % p for p in pairs[i:i + 8]))
lines += ["};", ""]
out = pathlib.Path(__file__).parent.parent / "src" / "voice_classes.inc"
out.write_text("\n".join(lines), encoding="utf-8", newline="\n")
print(out, len(pairs))
