#include "Display.h"

#include <span>

namespace ac8e {
    
Display::Display() = default;

void Display::clear()
{
    m_pixels.fill(0);
    m_dirty = true;
}

bool Display::draw(uint8_t x, uint8_t y, std::span<const uint8_t> sprite)
{
    bool collision = false;

    for (uint8_t row = 0; row < static_cast<uint8_t>(sprite.size()); ++row) {
        const uint8_t spriteByte = sprite[row];
        const uint8_t py = (y + row) % C8::SCREEN_HEIGHT;

        for (uint8_t col = 0; col < 8; ++col) {
            // Only process set bits in the sprite byte
            if ((spriteByte & (0x80 >> col)) == 0) continue;

            const uint8_t px  = (x + col) % C8::SCREEN_WIDTH;
            uint8_t& pixel    = m_pixels[py * C8::SCREEN_WIDTH + px];

            if (pixel == 1) collision = true;
            pixel ^= 1;
        }
    }

    m_dirty = true;
    return collision;
}

std::span<const uint8_t> Display::getPixels() const
{
    return m_pixels;
}

bool Display::isDirty() const
{
    return m_dirty;
}

void Display::clearDirty()
{
    m_dirty = false;
}

}
