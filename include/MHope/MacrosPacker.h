#pragma once
#include "Packer.h"
#include "MacrosUtils.h"

#define PAIR_NAME(pair) PAIR_NAME_I pair 
#define PAIR_NAME_I(t, n) n

#define PAIR_TYPE(pair) PAIR_TYPE_I pair 
#define PAIR_TYPE_I(t, n) t

#define GEN_TYPE(ctx, pair) PAIR_TYPE(pair)

#define GEN_METHOD(ctx, idx, pair) \
    PAIR_TYPE(pair) PP_CAT(ctx, PAIR_NAME(pair))() const { return std::get<idx>(_tp); }

#define PACK_TYPE_FAST(name, ...)                                                       \
    class name##Packer : public hope::Packer<PP_ENUM(GEN_TYPE, _, __VA_ARGS__)>         \
    {                                                                                   \
    public:                                                                             \
        name##Packer() = default;                                                       \
        name##Packer(hope::Packer<PP_ENUM(GEN_TYPE, _, __VA_ARGS__)> const& pk)        \
            : hope::Packer<PP_ENUM(GEN_TYPE, _, __VA_ARGS__)>(pk) {}                    \
        name##Packer(hope::Packer<PP_ENUM(GEN_TYPE, _, __VA_ARGS__)>&& pk)              \
            : hope::Packer<PP_ENUM(GEN_TYPE, _, __VA_ARGS__)>(std::move(pk)) {}         \
        PP_FOR_EACH_I(GEN_METHOD, Get, __VA_ARGS__)                                     \
    };


//endFile