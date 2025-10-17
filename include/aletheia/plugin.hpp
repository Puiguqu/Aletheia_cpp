#pragma once
#include <string>
#include <vector>

namespace aletheia {

struct Runtime; // fwd

struct Plugin {
    virtual ~Plugin() = default;
    virtual std::string name() const = 0;
    virtual void on_load(Runtime& rt) = 0;
    // Example hook: transform a “plan” into concrete steps
    virtual std::string plan(Runtime& rt, const std::string& input) = 0;
};

} // namespace aletheia
