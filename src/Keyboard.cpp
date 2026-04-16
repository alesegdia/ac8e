#include "Keyboard.h"

namespace ac8e {
  

void Keyboard::PressKey(uint8_t key)
{
    if (key >= 16) return;
    if (!m_keys[key]) m_lastPressed = key; // record first press
    m_keys[key] = true;
}

void Keyboard::ReleaseKey(uint8_t key)
{
    if (key >= 16) return;
    m_keys[key] = false;
}

bool Keyboard::IsPressed(uint8_t key) const
{
    if (key >= 16) return false;
    return m_keys[key];
}

uint8_t Keyboard::GetLastPressed() const
{
    return m_lastPressed;
}

void Keyboard::ClearLastPressed()
{
    m_lastPressed = kNoKey;
}


}