#include "ROMSelector.h"

#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <algorithm>
#include <string>
#include <vector>

namespace ac8e {

std::optional<std::filesystem::path>
selectROM(const std::filesystem::path& romsDir)
{
    if (!std::filesystem::exists(romsDir) || !std::filesystem::is_directory(romsDir))
        return std::nullopt;

    std::vector<std::filesystem::path> romPaths;
    for (const auto& entry : std::filesystem::directory_iterator(romsDir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".ch8")
            romPaths.push_back(entry.path());
    }

    if (romPaths.empty())
        return std::nullopt;

    std::ranges::sort(romPaths);

    std::vector<std::string> entries;
    entries.reserve(romPaths.size());
    for (const auto& p : romPaths)
        entries.push_back(p.stem().string());

    int  selected  = 0;
    bool confirmed = false;

    auto screen = ftxui::ScreenInteractive::TerminalOutput();
    auto menu   = ftxui::Menu(&entries, &selected);

    auto root = ftxui::CatchEvent(menu, [&](ftxui::Event event) {
        if (event == ftxui::Event::Return) {
            confirmed = true;
            screen.ExitLoopClosure()();
            return true;
        }
        if (event == ftxui::Event::Escape || event == ftxui::Event::Character('q')) {
            screen.ExitLoopClosure()();
            return true;
        }
        return false;
    });

    screen.Loop(root);

    if (!confirmed)
        return std::nullopt;

    return romPaths[static_cast<std::size_t>(selected)];
}

} // namespace ac8e
