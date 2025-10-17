#include "aletheia/retriever.hpp"
#include "aletheia/logger.hpp"

namespace aletheia {

struct DummyRetriever final : Retriever {
    std::string provider() const override { return "dummy"; }
    std::vector<std::string> search(const std::string& query) override {
        log_dbg("Retriever[dummy]: query=" + query);
        return { "doc: "+query, "doc: "+query+" (2)" };
    }
};

Retriever* make_retriever(const RetrieverConfig&){
    return new DummyRetriever();
}

} // namespace aletheia
