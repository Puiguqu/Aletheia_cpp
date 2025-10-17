#pragma once
#include <memory>
#include <vector>
#include <string>
#include "config.hpp"
#include "plugin.hpp"
#include "llm.hpp"
#include "retriever.hpp"

namespace aletheia {

struct Runtime {
    Config config;
    std::unique_ptr<LLM> llm;
    std::unique_ptr<Retriever> retriever;
    std::vector<std::unique_ptr<Plugin>> plugins;

    // helpers
    std::string llm_generate(const std::string& prompt) {
        return llm ? llm->generate(prompt) : std::string{};
    }
};

bool init_runtime(Runtime& rt, const std::string& cfg_path);
bool load_plugins(Runtime& rt);

} // namespace aletheia
