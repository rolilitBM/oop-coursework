#pragma once

namespace motion
{
    class IScalable
    {
    public:
        virtual ~IScalable() noexcept = default;

        virtual void Scale(double factor) = 0;
        [[nodiscard]] virtual double GetScale() const = 0;
    };
}
