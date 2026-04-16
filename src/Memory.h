#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <string_view>
#include "constants.h"

namespace ac8e {
    
class Memory {
public:
    Memory();

    void     loadFont();
    [[nodiscard]] bool loadROM(std::string_view path);

    [[nodiscard]] uint8_t read(uint16_t address) const;
    void                  write(uint16_t address, uint8_t value);

    [[nodiscard]] std::span<const uint8_t> data() const;

private:
    std::array<uint8_t, C8::RAM_SIZE> m_ram{};
};


}