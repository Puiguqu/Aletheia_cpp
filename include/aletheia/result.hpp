#pragma once
#include <string>
#include <variant>
#include <optional>

namespace aletheia {

template<typename T>
struct Result {
    std::optional<T> ok;
    std::optional<std::string> err;

    static Result okv(T v) { return Result{std::move(v), std::nullopt}; }
    static Result error(std::string e) { return Result{std::nullopt, std::move(e)}; }
    explicit operator bool() const { return ok.has_value(); }
    const T& value() const { return *ok; }
};

} // namespace aletheia
