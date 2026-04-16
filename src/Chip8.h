#pragma once

#include <cstdint>
#include <span>
#include <string_view>
#include "Memory.h"
#include "Display.h"
#include "Keyboard.h"
#include "CPU.h"

namespace ac8e {
    
class Chip8 {
public:
    Chip8();

    [[nodiscard]] bool LoadROM(std::string_view path);
    void EmulateCycle();

    void SetKey(uint8_t key, bool pressed);

    [[nodiscard]] std::span<const uint8_t> GetDisplay() const;

    [[nodiscard]] bool IsDrawPending() const;
    void ClearDrawFlag();

    [[nodiscard]] bool IsSoundActive() const;

private:
    Memory   m_memory;
    Display  m_display;
    Keyboard m_keyboard;
    CPU      m_cpu;
};

}
