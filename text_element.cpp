#include "text_element.hpp"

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

    TextElement::~TextElement()
    {
        std::cout << "  [TextElement] УНИЧТОЖЕН: " << GetName() << "\n";
    }

    bool TextElement::IsReady() const
    {
        return !m_text.empty() && m_fontSize > 0;
    }

    std::string TextElement::Describe() const
    {
        return "Текст " + FormatHeader() + " \"" + m_text + "\" (" + m_font + ", "
               + std::to_string(m_fontSize) + "pt)";
    }

    std::unique_ptr<BaseElement> TextElement::Clone() const
    {
        return std::make_unique<TextElement>(*this);
    }
}
