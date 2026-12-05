// log.hpp
#pragma once
#include <format>
#include <sstream>
#include <utility>

namespace logging {

inline std::ostringstream buffer;

template <class... Args>
void debug(std::format_string<Args...> fmt, Args&&... args) {
    buffer << "[debug] " << std::format(fmt, std::forward<Args>(args)...) << '\n';
}

}  // namespace logging
