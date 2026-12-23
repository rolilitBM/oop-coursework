#pragma once

#include "base_element.hpp"
#include "i_scalable.hpp"
#include "source_file.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace motion
{
    class Image : public BaseElement, public IScalable
    {
    private:
        std::shared_ptr<SourceFile> m_source{};
        double m_scale{ 1.0 };

        struct ShallowTag {};
        Image(const Image& other, ShallowTag);

    public:
        Image();
        Image(std::string_view name, std::shared_ptr<SourceFile> source, double x = 0.0, double y = 0.0);

        Image(const Image& other);
        Image(Image&& other) noexcept;
        Image& operator=(const Image& other);
        Image& operator=(Image&& other) noexcept;
        ~Image() noexcept override;

        [[nodiscard]] Image ShallowCopy() const;

        void SetSource(std::shared_ptr<SourceFile> source)
        {
            m_source = std::move(source);
        }

        void RenameSource(std::string_view newPath);

        void Scale(double factor) override;
        [[nodiscard]] double GetScale() const override
        {
            return m_scale;
        }

        [[nodiscard]] std::string GetKind() const;
        [[nodiscard]] bool IsReady() const override;
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseElement> Clone() const override;
    };
}
