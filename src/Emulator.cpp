#include "Emulator.h"
#include "constants.h"

#include <print>

namespace ac8e {

Emulator::Emulator(int windowScale)
    : m_platform(windowScale)
{}

bool Emulator::Init()
{
    if (!m_platform.Init()) {
        std::println(stderr, "Failed to initialise SDL platform");
        return false;
    }
    return true;
}

bool Emulator::LoadROM(std::string_view path)
{
    if (!m_chip8.LoadROM(path)) {
        std::println(stderr, "Failed to load ROM: {}", path);
        return false;
    }
    return true;
}

void Emulator::Run()
{
    m_lastTime    = Clock::now();
    m_accumulator = 0.0;

    constexpr int    kCyclesPerFrame = C8::CPU_SPEED / C8::TIMER_FREQ;
    constexpr double kFrameTime      = 1.0 / C8::TIMER_FREQ;

    bool quit = false;
    while (!quit) {
        m_platform.ProcessEvents(m_chip8, quit);

        const auto   now     = Clock::now();
        const double elapsed = std::chrono::duration_cast<Duration>(now - m_lastTime).count();
        m_lastTime    = now;
        m_accumulator += elapsed;

        while (m_accumulator >= kFrameTime) {
            for (int i = 0; i < kCyclesPerFrame; ++i)
                m_chip8.EmulateCycle();

            if (m_chip8.IsDrawPending()) {
                m_platform.Render(m_chip8.GetDisplay());
                m_chip8.ClearDrawFlag();
            }

            m_platform.SetBeepActive(m_chip8.IsSoundActive());
            m_accumulator -= kFrameTime;
        }
    }
}

} // namespace ac8e
