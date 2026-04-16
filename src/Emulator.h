#pragma once

#include "Chip8.h"
#include "Platform.h"

#include <chrono>
#include <string_view>

namespace ac8e {

class Emulator {
public:
    explicit Emulator(int windowScale);

    [[nodiscard]] bool Init();
    [[nodiscard]] bool LoadROM(std::string_view path);
    void Run();

private:
    Chip8    m_chip8;
    Platform m_platform;

    using Clock    = std::chrono::steady_clock;
    using Duration = std::chrono::duration<double>;

    Clock::time_point m_lastTime{};
    double            m_accumulator{0.0};
};

} // namespace ac8e
