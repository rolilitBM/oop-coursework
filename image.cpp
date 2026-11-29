#include "image.hpp"

#include <iostream>
#include <utility>

namespace motion
{
    Image::Image()
        : BaseElement{}
    {
        std::cout << "  [Image] создано по умолчанию: " << GetName() << "\n";
    }

    Image::Image(std::string_view name, std::shared_ptr<SourceFile> source, double x, double y)
        : BaseElement{ name, x, y }
        , m_source{ std::move(source) }
    {
        std::cout << "  [Image] создано: " << GetName() << "\n";
    }

    Image::Image(const Image& other, ShallowTag)
        : BaseElement{ other }
        , m_source{ other.m_source }
    {
        std::cout << "  [Image] поверхностная копия: " << GetName() << "\n";
    }

    Image::Image(const Image& other)
        : BaseElement{ other }
        , m_source{ other.m_source ? std::make_shared<SourceFile>(*other.m_source) : nullptr }
    {
        std::cout << "  [Image] глубокая копия: " << GetName() << "\n";
    }

    Image::Image(Image&& other)
        : BaseElement{ std::move(other) }
        , m_source{ std::move(other.m_source) }
    {
        std::cout << "  [Image] перемещено: " << GetName() << "\n";
    }

    Image& Image::operator=(const Image& other)
    {
        if (this == &other)
        {
            std::cout << "  [Image] самоприсваивание проигнорировано (" << GetName() << ")\n";
            return *this;
        }

        BaseElement::operator=(other);
        m_source = other.m_source ? std::make_shared<SourceFile>(*other.m_source) : nullptr;
        return *this;
    }

    Image& Image::operator=(Image&& other)
    {
        if (this == &other)
        {
            return *this;
        }

        BaseElement::operator=(std::move(other));
        m_source = std::move(other.m_source);
        return *this;
    }

    Image::~Image()
    {
        std::cout << "  [Image] УНИЧТОЖЕНО: " << GetName() << "\n";
    }

    Image Image::ShallowCopy() const
    {
        return Image{ *this, ShallowTag{} };
    }

    void Image::RenameSource(std::string_view newPath)
    {
        if (m_source)
        {
            m_source->UpdatePath(newPath);
        }
    }

    bool Image::IsReady() const
    {
        return m_source != nullptr && m_source->IsAvailable();
    }

    std::string Image::Describe() const
    {
        std::string sourceText = m_source ? std::string{ m_source->GetPath() } : "<нет>";
        return BaseElement::Describe() + ", тип=Изображение, источник=" + sourceText;
    }

    std::unique_ptr<BaseElement> Image::Clone() const
    {
        return std::make_unique<Image>(*this);
    }
}
