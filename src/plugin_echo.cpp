#include "aletheia/plugin.hpp"
#include "aletheia/registry.hpp"
#include "aletheia/runtime.hpp"
#include "aletheia/logger.hpp"
#include <memory>

namespace aletheia {

struct EchoPlugin final : Plugin {
    std::string name() const override { return "echo"; }
    void on_load(Runtime& rt) override {
        log_info("plugin[echo]: loaded. llm="+ (rt.llm? rt.llm->provider() : "none"));
    }
    std::string plan(Runtime& rt, const std::string& input) override {
        auto context = rt.retriever ? rt.retriever->search(input) : std::vector<std::string>{};
        auto llm_out = rt.llm_generate("Summarise: " + input);
        return "ECHO_PLAN\n- input: " + input + "\n- ctx0: " +
               (context.empty()? "(none)" : context[0]) + "\n- llm: " + llm_out;
    }
};

// self-register
static Register reg_echo("echo", []{
    return std::make_unique<EchoPlugin>();
});

} // namespace aletheia
