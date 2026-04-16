#pragma once

#include <SDL2/SDL.h>
#include <cstdint>
#include <memory>
#include <span>

namespace ac8e {
    
class Chip8;

class Platform {
public:
    explicit Platform(int scale = 10);
    ~Platform();

    [[nodiscard]] bool Init();

    void ProcessEvents(Chip8& chip8, bool& quit);

    // Blit the 64×32 pixel framebuffer (values 0 or 1) to the window.
    void Render(std::span<const uint8_t> pixels);

    // Pause or unpause the audio callback (buzzer on/off).
    void SetBeepActive(bool active);

private:
    static void AudioCallback(void* userdata, Uint8* stream, int len);

    struct SdlWindowDeleter   { void operator()(SDL_Window*   w) const { SDL_DestroyWindow(w);   } };
    struct SdlRendererDeleter { void operator()(SDL_Renderer* r) const { SDL_DestroyRenderer(r); } };
    struct SdlTextureDeleter  { void operator()(SDL_Texture*  t) const { SDL_DestroyTexture(t);  } };

    std::unique_ptr<SDL_Window,   SdlWindowDeleter>   m_window;
    std::unique_ptr<SDL_Renderer, SdlRendererDeleter> m_renderer;
    std::unique_ptr<SDL_Texture,  SdlTextureDeleter>  m_texture;
    SDL_AudioDeviceID m_audioDevice{0};

    int  m_scale;
    bool m_beepActive{false};

    // Audio state
    int m_audioSampleIndex{0};
};

}
