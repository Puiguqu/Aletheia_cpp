#pragma once
#include <string>
#include <vector>
#include <optional>

namespace aletheia {

struct LLMConfig {
    std::string provider;
    std::string model;
};

struct RetrieverConfig {
    std::string provider;
};

struct Config {
    std::string log_level = "info";
    LLMConfig llm;
    RetrieverConfig retriever;
    std::vector<std::string> plugins;
};

std::optional<Config> load_config(const std::string& path);

} // namespace aletheia
