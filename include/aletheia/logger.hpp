#pragma once
#include <string_view>

namespace aletheia {
enum class LogLevel { trace, debug_, info, warn, error_, fatal };

void set_log_level(LogLevel level);
void log(LogLevel level, std::string_view msg);

inline void log_info(std::string_view m){ log(LogLevel::info, m); }
inline void log_warn(std::string_view m){ log(LogLevel::warn, m); }
inline void log_err (std::string_view m){ log(LogLevel::error_, m); }
inline void log_dbg (std::string_view m){ log(LogLevel::debug_, m); }

} // namespace aletheia
