#include "text_element.hpp"
#include "exceptions.hpp"

#include <iostream>

namespace motion
{
    TextElement::TextElement()
        : BaseElement{}
    {
        std::cout << "  [TextElement] создан по умолчанию: " << GetName() << "\n";
    }

    TextElement::TextElement(std::string_view name, std::string_view text, std::string_view font,
                             int fontSize, double x, double y)
        : BaseElement{ name, x, y }
        , m_text{ text }
        , m_font{ font }
        , m_fontSize{ fontSize }
    {
        std::cout << "  [TextElement] создан: " << GetName() << "\n";
    }

    TextElement::~TextElement() noexcept
    {
        std::cout << "  [TextElement] УНИЧТОЖЕН: " << GetName() << "\n";
    }

    void TextElement::Scale(double factor)
    {
        if (factor <= 0.0)
        {
            throw InvalidScaleError{ factor };
        }

        m_scale *= factor;
    }

    std::string TextElement::GetKind() const
    {
        return "текстовый элемент";
    }

    bool TextElement::IsReady() const
    {
        return !m_text.empty() && m_fontSize > 0;
    }

    std::string TextElement::Describe() const
    {
        return "Текст " + FormatHeader() + " \"" + m_text + "\" (" + m_font + ", "
               + std::to_string(m_fontSize) + "pt, масштаб=" + std::to_string(m_scale) + ")";
    }

    std::unique_ptr<BaseElement> TextElement::Clone() const
    {
        return std::make_unique<TextElement>(*this);
    }

    bool TextElement::operator==(const TextElement& other) const
    {
        return m_text == other.m_text && m_font == other.m_font && m_fontSize == other.m_fontSize;
    }
}
