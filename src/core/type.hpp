#pragma once

#include "common.hpp"

namespace core {

using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

using s8 = int8_t;
using s16 = int16_t;
using s32 = int32_t;
using s64 = int64_t;

using f32 = float_t;
using f64 = double_t;

constexpr u8 U8_MAX = std::numeric_limits<u8>::max();
constexpr u8 U8_MIN = std::numeric_limits<u8>::min();
constexpr u16 U16_MAX = std::numeric_limits<u16>::max();
constexpr u16 U16_MIN = std::numeric_limits<u16>::min();
constexpr u32 U32_MAX = std::numeric_limits<u32>::max();
constexpr u32 U32_MIN = std::numeric_limits<u32>::min();
constexpr u64 U64_MAX = std::numeric_limits<u64>::max();
constexpr u64 U64_MIN = std::numeric_limits<u64>::min();

constexpr s8 S8_MAX = std::numeric_limits<s8>::max();
constexpr s8 S8_MIN = std::numeric_limits<s8>::min();
constexpr s16 S16_MAX = std::numeric_limits<s16>::max();
constexpr s16 S16_MIN = std::numeric_limits<s16>::min();
constexpr s32 S32_MAX = std::numeric_limits<s32>::max();
constexpr s32 S32_MIN = std::numeric_limits<s32>::min();
constexpr s64 S64_MAX = std::numeric_limits<s64>::max();
constexpr s64 S64_MIN = std::numeric_limits<s64>::min();

constexpr f32 F32_MAX = std::numeric_limits<f32>::max();
constexpr f32 F32_MIN = std::numeric_limits<f32>::lowest();
constexpr f32 F32_POS_NORM_MIN = std::numeric_limits<f32>::min();
constexpr f32 F32_EPS = std::numeric_limits<f32>::epsilon();
constexpr f64 F64_MAX = std::numeric_limits<f64>::max();
constexpr f64 F64_MIN = std::numeric_limits<f64>::lowest();
constexpr f64 F64_POS_NORM_MIN = std::numeric_limits<f64>::min();
constexpr f64 F64_EPS = std::numeric_limits<f64>::epsilon();

template<typename T>
concept Sized = requires(const T& value) {
    value.size();
};

template<Sized T>
inline u32 size_u32(const T& value) {
    return static_cast<u32>(value.size());
}

}