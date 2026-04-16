#pragma once

#include <filesystem>
#include <optional>

namespace ac8e {

// Displays a terminal UI menu listing all .ch8 files in romsDir.
// Returns the selected file path, or std::nullopt if the user cancelled.
[[nodiscard]] std::optional<std::filesystem::path>
selectROM(const std::filesystem::path& romsDir);

} // namespace ac8e
