#pragma once
#include <string>

namespace aletheia {

struct LLMConfig;
struct Runtime;

struct LLM {
    virtual ~LLM() = default;
    virtual std::string provider() const = 0;
    virtual std::string generate(const std::string& prompt) = 0;
};

LLM* make_llm(const LLMConfig& cfg); // factory

} // namespace aletheia
