#include "aletheia/logger.hpp"
#include <chrono>
#include <cstdio>
#include <mutex>

namespace aletheia {
static LogLevel g_level = LogLevel::info;
static std::mutex g_mu;

void set_log_level(LogLevel level){ g_level = level; }

static const char* lvl(LogLevel L){
    switch(L){
        case LogLevel::trace: return "TRACE";
        case LogLevel::debug_:return "DEBUG";
        case LogLevel::info:  return "INFO";
        case LogLevel::warn:  return "WARN";
        case LogLevel::error_:return "ERROR";
        case LogLevel::fatal: return "FATAL";
    }
    return "?";
}

void log(LogLevel level, std::string_view msg){
    if(static_cast<int>(level) < static_cast<int>(g_level)) return;
    std::lock_guard<std::mutex> lk(g_mu);
    auto now = std::chrono::system_clock::now().time_since_epoch();
    auto ms  = std::chrono::duration_cast<std::chrono::milliseconds>(now).count();
    std::fprintf(stderr, "[%lld] %s | %.*s\n",
        static_cast<long long>(ms), lvl(level), (int)msg.size(), msg.data());
}

} // namespace aletheia
