#pragma once

#include "base_element.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace motion
{
    class TextElement final : public BaseElement
    {
    private:
        std::string m_text{};
        std::string m_font{ "Arial" };
        int m_fontSize{ 24 };

    public:
        TextElement();
        TextElement(std::string_view name, std::string_view text, std::string_view font,
                    int fontSize, double x = 0.0, double y = 0.0);

        TextElement(const TextElement&) = default;
        TextElement(TextElement&&) = default;
        TextElement& operator=(const TextElement&) = default;
        TextElement& operator=(TextElement&&) = default;
        ~TextElement() override;

        void SetText(std::string_view text)
        {
            m_text = text;
        }

        [[nodiscard]] std::string_view GetText() const
        {
            return m_text;
        }

        [[nodiscard]] bool IsReady() const override;
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseElement> Clone() const override;
    };
}
