#pragma once
#include <string>
#include <vector>

namespace aletheia {

struct RetrieverConfig;

struct Retriever {
    virtual ~Retriever() = default;
    virtual std::string provider() const = 0;
    virtual std::vector<std::string> search(const std::string& query) = 0;
};

Retriever* make_retriever(const RetrieverConfig& cfg); // factory

} // namespace aletheia
