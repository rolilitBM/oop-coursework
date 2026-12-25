#pragma once

#include "base_element.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace motion
{
    class GuideLine final : public BaseElement
    {
    private:
        bool m_horizontal{ true };

    public:
        GuideLine() = default;
        GuideLine(std::string_view name, bool horizontal, double position);

        GuideLine(const GuideLine&) = default;
        GuideLine(GuideLine&&) noexcept = default;
        GuideLine& operator=(const GuideLine&) = default;
        GuideLine& operator=(GuideLine&&) noexcept = default;
        ~GuideLine() noexcept override;

        [[nodiscard]] std::string GetKind() const;
        [[nodiscard]] bool IsReady() const override;
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseElement> Clone() const override;
    };
}
