#pragma once

/*
 *  Pre Processor Macroses
 */  

// ARG COUNTER
#define PP_NARGS(...) PP_NARGS_IMPL(__VA_ARGS__, 8,7,6,5,4,3,2,1,0)
#define PP_NARGS_IMPL(_1,_2,_3,_4,_5,_6,_7,_8,N,...) N

// CAT
#define PP_CAT(a, b) PP_CAT_I(a, b)
#define PP_CAT_I(a, b) a ## b

// EXTEND
#define PP_EXTEND(...) __VA_ARGS__

// SUPPORT FOR_EACH 1..8
#define PP_FOR_EACH_1(f, ctx, e1, ...) f(ctx, e1)
#define PP_FOR_EACH_2(f, ctx, e1, ...) f(ctx, e1) PP_FOR_EACH_1(f, ctx, __VA_ARGS__)
#define PP_FOR_EACH_3(f, ctx, e1, ...) f(ctx, e1) PP_FOR_EACH_2(f, ctx, __VA_ARGS__)
#define PP_FOR_EACH_4(f, ctx, e1, ...) f(ctx, e1) PP_FOR_EACH_3(f, ctx, __VA_ARGS__)
#define PP_FOR_EACH_5(f, ctx, e1, ...) f(ctx, e1) PP_FOR_EACH_4(f, ctx, __VA_ARGS__)
#define PP_FOR_EACH_6(f, ctx, e1, ...) f(ctx, e1) PP_FOR_EACH_5(f, ctx, __VA_ARGS__)
#define PP_FOR_EACH_7(f, ctx, e1, ...) f(ctx, e1) PP_FOR_EACH_6(f, ctx, __VA_ARGS__)
#define PP_FOR_EACH_8(f, ctx, e1, ...) f(ctx, e1) PP_FOR_EACH_7(f, ctx, __VA_ARGS__)

// SUPPORT FOR_EACH_IMPL to args count define
#define PP_FOR_EACH_IMPL(f, ctx, N, ...) \
    PP_CAT(PP_FOR_EACH_, N)(f, ctx, __VA_ARGS__)

// FOR_EACH
#define PP_FOR_EACH(f, ctx, ...) \
    PP_EXTEND(PP_FOR_EACH_IMPL(f, ctx, PP_NARGS(__VA_ARGS__), __VA_ARGS__))

// SUPPORT FOR_EACH_aI 1..8
#define PP_FOR_EACH_I_1(f, ctx, N, e1, ...) f(ctx, N - 1, e1)
#define PP_FOR_EACH_I_2(f, ctx, N, e1, ...) f(ctx, N - 2, e1) PP_FOR_EACH_I_1(f, ctx, N, __VA_ARGS__)
#define PP_FOR_EACH_I_3(f, ctx, N, e1, ...) f(ctx, N - 3, e1) PP_FOR_EACH_I_2(f, ctx, N, __VA_ARGS__)
#define PP_FOR_EACH_I_4(f, ctx, N, e1, ...) f(ctx, N - 4, e1) PP_FOR_EACH_I_3(f, ctx, N, __VA_ARGS__)
#define PP_FOR_EACH_I_5(f, ctx, N, e1, ...) f(ctx, N - 5, e1) PP_FOR_EACH_I_4(f, ctx, N, __VA_ARGS__)
#define PP_FOR_EACH_I_6(f, ctx, N, e1, ...) f(ctx, N - 6, e1) PP_FOR_EACH_I_5(f, ctx, N, __VA_ARGS__)
#define PP_FOR_EACH_I_7(f, ctx, N, e1, ...) f(ctx, N - 7, e1) PP_FOR_EACH_I_6(f, ctx, N, __VA_ARGS__)
#define PP_FOR_EACH_I_8(f, ctx, N, e1, ...) f(ctx, N - 8, e1) PP_FOR_EACH_I_7(f, ctx, N, __VA_ARGS__)

// SUPPORT FOR_EACH_I_IMPL to args count define
#define PP_FOR_EACH_I_IMPL(f, ctx, N, ...) \
    PP_CAT(PP_FOR_EACH_I_, N)(f, ctx, N, __VA_ARGS__)

// FOR_EACH_I
#define PP_FOR_EACH_I(f, ctx, ...) \
    PP_EXTEND(PP_FOR_EACH_I_IMPL(f, ctx, PP_NARGS(__VA_ARGS__), __VA_ARGS__))

// SUPPORT ENUM 1..8
#define PP_ENUM_1(f, ctx, e1, ...) f(ctx, e1)
#define PP_ENUM_2(f, ctx, e1, ...) f(ctx, e1), PP_ENUM_1(f, ctx, __VA_ARGS__)
#define PP_ENUM_3(f, ctx, e1, ...) f(ctx, e1), PP_ENUM_2(f, ctx, __VA_ARGS__)
#define PP_ENUM_4(f, ctx, e1, ...) f(ctx, e1), PP_ENUM_3(f, ctx, __VA_ARGS__)
#define PP_ENUM_5(f, ctx, e1, ...) f(ctx, e1), PP_ENUM_4(f, ctx, __VA_ARGS__)
#define PP_ENUM_6(f, ctx, e1, ...) f(ctx, e1), PP_ENUM_5(f, ctx, __VA_ARGS__)
#define PP_ENUM_7(f, ctx, e1, ...) f(ctx, e1), PP_ENUM_6(f, ctx, __VA_ARGS__)
#define PP_ENUM_8(f, ctx, e1, ...) f(ctx, e1), PP_ENUM_7(f, ctx, __VA_ARGS__)

// SUPPORT ENUM_IMPL to args count define
// ENUM work almost as PP_FOR_EACH, but ENUM adds commas between elements
#define PP_ENUM_IMPL(f, ctx, N, ...) \
    PP_CAT(PP_ENUM_, N)(f, ctx, __VA_ARGS__)

// ENUM
#define PP_ENUM(f, ctx, ...) PP_EXTEND(PP_ENUM_IMPL(f, ctx, PP_NARGS(__VA_ARGS__), __VA_ARGS__))
