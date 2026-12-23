#pragma once

#include <string_view>

namespace motion
{
    class IInterpolator
    {
    public:
        virtual ~IInterpolator() noexcept = default;

        [[nodiscard]] virtual double Evaluate(double t) const = 0;
        [[nodiscard]] virtual std::string_view GetName() const = 0;
    };
}
