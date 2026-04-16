#include "Platform.h"
#include "Chip8.h"
#include "constants.h"

#include <SDL2/SDL.h>
#include <array>
#include <cmath>

namespace ac8e {
    
// ---------------------------------------------------------------------------
// CHIP-8 hex key → SDL scancode mapping.
// The 4×4 grid layout is preserved: 1234 / QWER / ASDF / ZXCV
// ---------------------------------------------------------------------------
static constexpr std::array<SDL_Scancode, 16> kKeyMap = {{
    SDL_SCANCODE_X,    // 0x0
    SDL_SCANCODE_1,    // 0x1
    SDL_SCANCODE_2,    // 0x2
    SDL_SCANCODE_3,    // 0x3
    SDL_SCANCODE_Q,    // 0x4
    SDL_SCANCODE_W,    // 0x5
    SDL_SCANCODE_E,    // 0x6
    SDL_SCANCODE_A,    // 0x7
    SDL_SCANCODE_S,    // 0x8
    SDL_SCANCODE_D,    // 0x9
    SDL_SCANCODE_Z,    // 0xA
    SDL_SCANCODE_C,    // 0xB
    SDL_SCANCODE_4,    // 0xC
    SDL_SCANCODE_R,    // 0xD
    SDL_SCANCODE_F,    // 0xE
    SDL_SCANCODE_V,    // 0xF
}};

// ---------------------------------------------------------------------------
// Audio
// ---------------------------------------------------------------------------
static constexpr int   kSampleRate    = 44100;
static constexpr int   kAmplitude     = 3000;
static constexpr float kToneFrequency = 440.0f;

void Platform::AudioCallback(void* userdata, Uint8* stream, int len)
{
    Platform* self = static_cast<Platform*>(userdata);
    Sint16*   buf  = reinterpret_cast<Sint16*>(stream);
    const int samples = len / sizeof(Sint16);

    if (!self->m_beepActive) {
        SDL_memset(stream, 0, static_cast<std::size_t>(len));
        return;
    }

    for (int i = 0; i < samples; ++i) {
        // Square wave: positive half when sin > 0, negative otherwise
        const float t      = static_cast<float>(self->m_audioSampleIndex++) / kSampleRate;
        const float sample = std::sin(2.0f * 3.14159265f * kToneFrequency * t);
        buf[i] = static_cast<Sint16>(sample >= 0.0f ? kAmplitude : -kAmplitude);
    }
}

// ---------------------------------------------------------------------------
// Platform
// ---------------------------------------------------------------------------
Platform::Platform(int scale)
    : m_scale(scale)
{
}

Platform::~Platform()
{
    if (m_audioDevice) SDL_CloseAudioDevice(m_audioDevice);
    // unique_ptrs for texture/renderer/window auto-cleanup in reverse declaration order
    SDL_Quit();
}

bool Platform::Init()
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
        return false;

    m_window.reset(SDL_CreateWindow(
        "CHIP-8 Emulator",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        C8::SCREEN_WIDTH  * m_scale,
        C8::SCREEN_HEIGHT * m_scale,
        SDL_WINDOW_SHOWN));
    if (!m_window) return false;

    m_renderer.reset(SDL_CreateRenderer(m_window.get(), -1, SDL_RENDERER_ACCELERATED));
    if (!m_renderer) return false;

    // Texture holds the raw 64×32 RGBA pixel data
    m_texture.reset(SDL_CreateTexture(
        m_renderer.get(),
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_STREAMING,
        C8::SCREEN_WIDTH,
        C8::SCREEN_HEIGHT));
    if (!m_texture) return false;

    // Audio
    SDL_AudioSpec want{};
    want.freq     = kSampleRate;
    want.format   = AUDIO_S16SYS;
    want.channels = 1;
    want.samples  = 512;
    want.callback = AudioCallback;
    want.userdata = this;

    m_audioDevice = SDL_OpenAudioDevice(nullptr, 0, &want, nullptr, 0);
    if (m_audioDevice == 0) return false;

    SDL_PauseAudioDevice(m_audioDevice, 0); // start audio thread (initially silent)
    return true;
}

void Platform::ProcessEvents(Chip8& chip8, bool& quit)
{
    const Uint8* kbd = SDL_GetKeyboardState(nullptr);

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quit = true;
            return;
        }
        if (event.type == SDL_KEYDOWN &&
            event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
            quit = true;
            return;
        }
    }

    // Update all 16 keys every frame from the keyboard state snapshot
    for (uint8_t i = 0; i < 16; ++i) {
        chip8.SetKey(i, kbd[kKeyMap[i]] != 0);
    }
}

void Platform::Render(std::span<const uint8_t> pixels)
{
    void* texPixels = nullptr;
    int   pitch     = 0;
    SDL_LockTexture(m_texture.get(), nullptr, &texPixels, &pitch);

    Uint32* dst = static_cast<Uint32*>(texPixels);
    for (int i = 0; i < C8::SCREEN_WIDTH * C8::SCREEN_HEIGHT; ++i) {
        dst[i] = pixels[static_cast<size_t>(i)] ? 0xFFFFFFFF : 0x000000FF; // white / black, full alpha
    }

    SDL_UnlockTexture(m_texture.get());
    SDL_RenderClear(m_renderer.get());
    SDL_RenderCopy(m_renderer.get(), m_texture.get(), nullptr, nullptr);
    SDL_RenderPresent(m_renderer.get());
}

void Platform::SetBeepActive(bool active)
{
    m_beepActive = active;
}

}