#pragma once

#include "duration.hpp"

#include <functional>
#include <span>
#include <string>
#include <utility>
#include <variant>

namespace motion
{
    struct Keyframe
    {
        std::string name{};
        Duration duration{};
        double opacity{ 100.0 };
        bool rendered{ false };
    };

    struct FadeAction
    {
        double targetOpacity{ 0.0 };
        Duration duration{};
    };

    struct MoveAction
    {
        double dx{ 0.0 };
        double dy{ 0.0 };
        Duration duration{};
    };

    struct WaitAction
    {
        Duration duration{};
    };

    using AnimationAction = std::variant<FadeAction, MoveAction, WaitAction>;

    template <typename... Handlers>
    struct Overloaded : Handlers...
    {
        using Handlers::operator()...;
    };

    inline Duration TotalDuration(std::span<const Duration> items)
    {
        Duration sum{};
        for (const Duration d : items)
        {
            sum += d;
        }
        return sum;
    }

    class EasingRunner
    {
    private:
        std::function<double(double)> m_curve{};

    public:
        explicit EasingRunner(std::function<double(double)> curve)
            : m_curve{ std::move(curve) }
        {}

        void SetCurve(std::function<double(double)> curve)
        {
            m_curve = std::move(curve);
        }

        [[nodiscard]] double Run(double t) const
        {
            return m_curve(t);
        }
    };
}
