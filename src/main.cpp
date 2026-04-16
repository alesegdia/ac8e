#include "Emulator.h"
#include "ROMSelector.h"

#include <filesystem>
#include <print>
#include <string>

using namespace ac8e;

int main(int argc, char* argv[])
{
    std::string romPath;

    if (argc >= 2) {
        romPath = argv[1];
    } else {
        // Prefer roms/ next to the executable; fall back to CWD
        const std::filesystem::path exeDir = std::filesystem::path(argv[0]).parent_path();
        std::filesystem::path romsDir = exeDir / "roms";
        if (!std::filesystem::exists(romsDir))
            romsDir = std::filesystem::current_path() / "roms";

        const auto selected = selectROM(romsDir);
        if (!selected)
            return 0;

        romPath = selected->string();
    }

    constexpr int kWindowScale = 10; // 10× scale → 640×320 window
    Emulator emulator(kWindowScale);

    if (!emulator.LoadROM(romPath))
        return 1;

    if (!emulator.Init())
        return 1;

    emulator.Run();

    return 0;
}


