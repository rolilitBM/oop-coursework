#pragma once

#include "base_element.hpp"
#include "i_scalable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace motion
{
    class TextElement final : public BaseElement, public IScalable
    {
    private:
        std::string m_text{};
        std::string m_font{ "Arial" };
        int m_fontSize{ 24 };
        double m_scale{ 1.0 };

    public:
        TextElement();
        TextElement(std::string_view name, std::string_view text, std::string_view font,
                    int fontSize, double x = 0.0, double y = 0.0);

        TextElement(const TextElement&) = default;
        TextElement(TextElement&&) noexcept = default;
        TextElement& operator=(const TextElement&) = default;
        TextElement& operator=(TextElement&&) noexcept = default;
        ~TextElement() noexcept override;

        void SetText(std::string_view text)
        {
            m_text = text;
        }

        [[nodiscard]] std::string_view GetText() const
        {
            return m_text;
        }

        void Scale(double factor) override;
        [[nodiscard]] double GetScale() const override
        {
            return m_scale;
        }

        [[nodiscard]] std::string GetKind() const;
        [[nodiscard]] bool IsReady() const override;
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseElement> Clone() const override;

        [[nodiscard]] bool operator==(const TextElement& other) const;
    };
}
