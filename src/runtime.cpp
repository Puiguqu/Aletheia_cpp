#include "aletheia/runtime.hpp"
#include "aletheia/logger.hpp"
#include "aletheia/registry.hpp"

namespace aletheia {

bool init_runtime(Runtime& rt, const std::string& cfg_path){
    auto cfg = load_config(cfg_path);
    if(!cfg) return false;
    rt.config = *cfg;
    rt.llm = std::unique_ptr<LLM>( make_llm(rt.config.llm) );
    rt.retriever = std::unique_ptr<Retriever>( make_retriever(rt.config.retriever) );
    log_info("runtime: llm=" + rt.llm->provider() + ", retriever=" + rt.retriever->provider());
    return true;
}

bool load_plugins(Runtime& rt){
    for (auto& key : rt.config.plugins) {
        auto p = Registry::instance().create(key);
        if (!p) {
            log_warn("runtime: plugin not found: " + key);
            continue;
        }
        p->on_load(rt);
        rt.plugins.emplace_back(std::move(p));
    }
    return true;
}

} // namespace aletheia
