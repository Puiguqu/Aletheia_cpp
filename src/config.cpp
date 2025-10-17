#include "aletheia/config.hpp"
#include "aletheia/logger.hpp"
#include <nlohmann/json.hpp>
#include <fstream>

namespace aletheia {

static std::string to_lower(std::string s){
    for (auto& c: s) c = (char)std::tolower((unsigned char)c);
    return s;
}

std::optional<Config> load_config(const std::string& path){
    std::ifstream f(path);
    if(!f.is_open()){
        log_err("config: cannot open " + path);
        return std::nullopt;
    }
    nlohmann::json j;
    try { f >> j; }
    catch(const std::exception& e){
        log_err(std::string("config: parse error: ") + e.what());
        return std::nullopt;
    }

    Config c;
    if (j.contains("log_level")) c.log_level = j["log_level"].get<std::string>();
    c.llm.provider   = j["llm"]["provider"].get<std::string>();
    c.llm.model      = j["llm"]["model"].get<std::string>();
    c.retriever.provider = j["retriever"]["provider"].get<std::string>();
    for (auto& p : j["plugins"]) c.plugins.push_back(p.get<std::string>());

    // set logger level
    auto lvl = to_lower(c.log_level);
    if (lvl=="trace") set_log_level(LogLevel::trace);
    else if(lvl=="debug") set_log_level(LogLevel::debug_);
    else if(lvl=="info")  set_log_level(LogLevel::info);
    else if(lvl=="warn")  set_log_level(LogLevel::warn);
    else if(lvl=="error") set_log_level(LogLevel::error_);
    else set_log_level(LogLevel::info);

    return c;
}

} // namespace aletheia
