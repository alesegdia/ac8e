#pragma once

#include <array>
#include <cstdint>

namespace ac8e {
    

class Keyboard {
public:
    Keyboard() = default;

    static constexpr uint8_t kNoKey = 0xFF;

    void PressKey(uint8_t key);
    void ReleaseKey(uint8_t key);

    [[nodiscard]] bool    IsPressed(uint8_t key) const;

    // Returns the index of the last pressed key, or kNoKey if none.
    [[nodiscard]] uint8_t GetLastPressed() const;
    void ClearLastPressed();

private:
    std::array<bool, 16> m_keys{};
    uint8_t              m_lastPressed{kNoKey};
};

}