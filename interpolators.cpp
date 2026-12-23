#include "interpolators.hpp"

#include <algorithm>

namespace motion
{
    namespace
    {
        double Clamp01(double t)
        {
            return std::clamp(t, 0.0, 1.0);
        }
    }

    double LinearInterpolator::Evaluate(double t) const
    {
        return Clamp01(t);
    }

    std::string_view LinearInterpolator::GetName() const
    {
        return "Linear";
    }

    double EaseInOutInterpolator::Evaluate(double t) const
    {
        const double u = Clamp01(t);
        if (u < 0.5)
        {
            return 2.0 * u * u;
        }

        const double v = -2.0 * u + 2.0;
        return 1.0 - (v * v) / 2.0;
    }

    std::string_view EaseInOutInterpolator::GetName() const
    {
        return "EaseInOut";
    }
}
