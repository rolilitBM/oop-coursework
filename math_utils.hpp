#pragma once

#include <concepts>

namespace motion
{
    template <typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;

    template <Numeric T>
    [[nodiscard]] double Lerp(T from, T to, double t)
    {
        return static_cast<double>(from) + (static_cast<double>(to) - static_cast<double>(from)) * t;
    }
}
