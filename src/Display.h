#pragma once

#include <array>
#include <cstdint>
#include <span>
#include "constants.h"

namespace ac8e {
    
class Display {
public:
    Display();

    void clear();

    // Draws a sprite at (x, y); returns true if any pixel was erased (collision).
    [[nodiscard]] bool draw(uint8_t x, uint8_t y, std::span<const uint8_t> sprite);

    [[nodiscard]] std::span<const uint8_t> getPixels() const;

    [[nodiscard]] bool isDirty() const;
    void clearDirty();

private:
    std::array<uint8_t, C8::SCREEN_WIDTH * C8::SCREEN_HEIGHT> m_pixels{};
    bool m_dirty{false};
};

}