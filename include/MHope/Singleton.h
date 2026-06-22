#pragma once
#include <utility>
#include <concepts>

namespace hope
{
template <typename Derived>
class Singleton
{
protected:
    struct token { explicit token() {} };

    Singleton() = default;

public:
    Singleton(const Singleton&) = delete;
    Singleton(Singleton&&) = delete;
    Singleton& operator=(const Singleton&) = delete;
    Singleton& operator=(Singleton&&) = delete;

    static Derived& Instance() requires std::constructible_from<token>
    {
        static Derived der = Derived(token{});
        return der;
    }
};
}
