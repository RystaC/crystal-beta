#pragma once

#include "common.hpp"

namespace core {

// literal type must be sized in compile-time and must not have private field
// from https://zenn.dev/genf740/articles/2daf30854fa246

template<size_t N>
struct ConStr {
    char str[N] = {};

    ConStr() noexcept = default;

    consteval ConStr(const char (&s)[N + 1]) {
        for(size_t i = 0; i < N; ++i) {
            str[i] = s[i];
        }
    }

    constexpr explicit operator std::string_view() const {
        return std::string_view(str, N);
    }

    consteval auto operator[](size_t i) const {
        return str[i];
    }
};

// template deduction
template<size_t N>
ConStr(const char (&)[N]) -> ConStr<N - 1>;

}