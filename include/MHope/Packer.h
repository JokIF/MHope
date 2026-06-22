#pragma once
#include <any>
#include <tuple>

namespace hope
{
template <typename... Args>
class Packer
{
public:
    using Base = Packer<Args...>;

    Packer() = default;

    Packer(Args&&... args)
        : _tp(std::forward<Args>(args)...) {}

protected:
    std::tuple<Args...> _tp;
};

namespace AnyPacker
{
template <typename UnPackType>
bool anyUnpack(const std::any& toUnpack, UnPackType& unpacked)
{
    try
    {
        unpacked = std::any_cast<typename UnPackType::Base>(toUnpack);
    }
    catch(const std::bad_any_cast&)
    {
        return false;
    }
    
    return true;
}

template <typename... Args>
std::any anyPack(Args&&... args)
{
    return Packer<Args...>(std::forward<Args>(args)...);
}
} // namespace AnyPacker
} // namespace hope