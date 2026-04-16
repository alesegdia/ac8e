#include "Memory.h"

#include <algorithm>
#include <fstream>
#include <string>

namespace ac8e {
    
// Font sprites: 16 characters (0–F), 4×5 pixels each (5 bytes per char, upper nibble used).
static constexpr std::array<uint8_t, C8::FONT_SIZE> kFontData = {{
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80, // F
}};

Memory::Memory()
{
    loadFont();
}

void Memory::loadFont()
{
    std::copy(kFontData.begin(), kFontData.end(), m_ram.begin() + C8::FONT_START);
}

bool Memory::loadROM(std::string_view path)
{
    std::ifstream file{std::string{path}, std::ios::binary | std::ios::ate};
    if (!file) return false;

    const std::streamsize size = file.tellg();
    if (size <= 0 || size > static_cast<std::streamsize>(C8::RAM_SIZE - C8::START_ADDRESS))
        return false;

    file.seekg(0, std::ios::beg);
    file.read(reinterpret_cast<char*>(m_ram.data() + C8::START_ADDRESS), size);
    return file.good();
}

uint8_t Memory::read(uint16_t address) const
{
    return m_ram[address & (C8::RAM_SIZE - 1)];
}

void Memory::write(uint16_t address, uint8_t value)
{
    m_ram[address & (C8::RAM_SIZE - 1)] = value;
}

std::span<const uint8_t> Memory::data() const
{
    return m_ram;
}

}