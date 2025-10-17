#include "aletheia/llm.hpp"
#include "aletheia/config.hpp"
#include "aletheia/logger.hpp"
#include <memory>

namespace aletheia {

struct DummyLLM final : LLM {
    std::string model;
    std::string provider() const override { return "dummy"; }
    std::string generate(const std::string& prompt) override {
        log_dbg("LLM[dummy]: generating for prompt length=" + std::to_string(prompt.size()));
        return "[dummy-response] " + prompt;
    }
};

LLM* make_llm(const LLMConfig& cfg){
    auto* d = new DummyLLM();
    d->model = cfg.model;
    return d;
}

} // namespace aletheia
