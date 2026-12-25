#pragma once

#include "i_interpolator.hpp"

namespace motion
{
    class LinearInterpolator final : public IInterpolator
    {
    public:
        [[nodiscard]] double Evaluate(double t) const override;
        [[nodiscard]] std::string_view GetName() const override;
    };

    class EaseInOutInterpolator final : public IInterpolator
    {
    public:
        [[nodiscard]] double Evaluate(double t) const override;
        [[nodiscard]] std::string_view GetName() const override;
    };
}
