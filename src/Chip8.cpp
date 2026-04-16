#include "Chip8.h"

#include <span>
#include <string_view>

namespace ac8e {
    
Chip8::Chip8()
    : m_cpu(m_memory, m_display, m_keyboard)
{
}

bool Chip8::LoadROM(std::string_view path)
{
    m_memory.loadFont();
    return m_memory.loadROM(path);
}

void Chip8::EmulateCycle()
{
    m_cpu.EmulateCycle();
}

void Chip8::SetKey(uint8_t key, bool pressed)
{
    if (pressed)
        m_keyboard.PressKey(key);
    else
        m_keyboard.ReleaseKey(key);
}

std::span<const uint8_t> Chip8::GetDisplay() const
{
    return m_display.getPixels();
}

bool Chip8::IsDrawPending() const
{
    return m_display.isDirty();
}

void Chip8::ClearDrawFlag()
{
    m_display.clearDirty();
}

bool Chip8::IsSoundActive() const
{
    return m_cpu.GetSoundTimer() > 0;
}

}
