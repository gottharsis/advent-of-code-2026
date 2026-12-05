// log.hpp
#pragma once
#include <format>
#include <sstream>
#include <utility>

namespace logging {

inline std::ostringstream buffer;

template <class... Args>
void debug([[maybe_unused]] std::format_string<Args...> fmt, [[maybe_unused]] Args&&... args) {
#ifndef NDEBUG  // compiled out of release builds, like assert
    buffer << "[debug] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
#endif
}

}  // namespace logging
