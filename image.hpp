#pragma once

#include "base_element.hpp"
#include "source_file.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace motion
{
    class Image : public BaseElement
    {
    private:
        std::shared_ptr<SourceFile> m_source{};

        struct ShallowTag {};
        Image(const Image& other, ShallowTag);

    public:
        Image();
        Image(std::string_view name, std::shared_ptr<SourceFile> source, double x = 0.0, double y = 0.0);

        Image(const Image& other);
        Image(Image&& other);
        Image& operator=(const Image& other);
        Image& operator=(Image&& other);
        ~Image() override;

        [[nodiscard]] Image ShallowCopy() const;

        void SetSource(std::shared_ptr<SourceFile> source)
        {
            m_source = std::move(source);
        }

        void RenameSource(std::string_view newPath);

        [[nodiscard]] bool IsReady() const override;
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseElement> Clone() const override;
    };
}
