#pragma once

#include <string_view>

namespace Colors {
inline constexpr std::string_view RESET = "\033[0m";
inline constexpr std::string_view CLEAR_SCREEN = "\033[2J";
inline constexpr std::string_view RED = "\033[41m";
} // namespace Colors

namespace Cursor {
inline constexpr std::string_view INVISIBLE = "\033[?25l";
inline constexpr std::string_view VISIBLE = "\033[?25h";
} // namespace Cursor
