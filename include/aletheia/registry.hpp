#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <functional>
#include "plugin.hpp"

namespace aletheia {

class Registry {
public:
    using Factory = std::function<std::unique_ptr<Plugin>()>;

    static Registry& instance() {
        static Registry r; return r;
    }

    void add(Factory f, std::string key) {
        factories_[std::move(key)] = std::move(f);
    }

    std::unique_ptr<Plugin> create(const std::string& key) const {
        if (auto it = factories_.find(key); it != factories_.end())
            return it->second();
        return nullptr;
    }

private:
    std::unordered_map<std::string, Factory> factories_;
};

struct Register {
    Register(const std::string& key, Registry::Factory f) {
        Registry::instance().add(std::move(f), key);
    }
};

} // namespace aletheia
