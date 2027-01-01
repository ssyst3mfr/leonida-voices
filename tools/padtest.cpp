// Standalone regression test for issue #3. No game or controller required.
#include "../src/pad_names.h"
#include <cassert>
#include <cstdio>

int main() {
    using lv::formatPadName;
    assert(formatPadName(0, true) == "aucune");
    assert(formatPadName(0, false) == "none");
    assert(formatPadName(0x8000, true) == "Y / Triangle");
    assert(formatPadName(0x8100, true) == "LB + Y / L1 + Triangle");
    assert(formatPadName(0xf000, true) == "A + B + X + Y / Croix + Rond + Carr\xC3\xA9 + Triangle");
    assert(formatPadName(0xf000, false) == "A + B + X + Y / Cross + Circle + Square + Triangle");
    assert(formatPadName(0x40, true) == "L3");
    assert(formatPadName(0, 2) == "yok");
    assert(formatPadName(0, 3) == "нет");
    assert(formatPadName(0xf000, 3) == "A + B + X + Y / крестик + круг + квадрат + треугольник");
    assert(formatPadName(0x40, 3) == "L3");
    assert(formatPadName(0, 4) == "nenhum");
    assert(formatPadName(0xf000, 4) == "A + B + X + Y / Cruz + Círculo + Quadrado + Triângulo");
    assert(formatPadName(0x40, 4) == "L3");
    assert(formatPadName(0, 5) == "لا شيء" && formatPadName(0x1000, 5) == "A / Cross");
    for (unsigned mask = 1; mask <= 0xffff; ++mask) {
        for (bool french : {false, true}) {
            const auto text = formatPadName(mask, french);
            assert(!text.empty());
            assert((text.find("Triangle") != std::string::npos) == bool(mask & 0x8000));
            assert((text.find(french ? "Croix" : "Cross") != std::string::npos) == bool(mask & 0x1000));
            assert((text.find(french ? "Rond" : "Circle") != std::string::npos) == bool(mask & 0x2000));
            assert((text.find(french ? "Carr\xC3\xA9" : "Square") != std::string::npos) == bool(mask & 0x4000));
        }
        const auto ru = formatPadName(mask, 3);
        assert((ru.find("треугольник") != std::string::npos) == bool(mask & 0x8000));
        assert((ru.find("крестик") != std::string::npos) == bool(mask & 0x1000));
        assert((ru.find("круг") != std::string::npos) == bool(mask & 0x2000));
        assert((ru.find("квадрат") != std::string::npos) == bool(mask & 0x4000));
    }
    puts("PASS: all 65536 controller masks in French, English and Russian, Portuguese names");
}
