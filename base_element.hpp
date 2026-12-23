#pragma once

#include <memory>
#include <ostream>
#include <string>
#include <string_view>

namespace motion
{
    class Project;

    class BaseElement
    {
    private:
        static constexpr auto BASE_NAME = "unnamed";
        static constexpr double MIN_OPACITY = 0.0;
        static constexpr double MAX_OPACITY = 100.0;

        inline static int m_lastId{ 0 };

        int m_id{ 0 };
        std::string m_name{ BASE_NAME };
        double m_x{ 0.0 };
        double m_y{ 0.0 };
        double m_opacity{ MAX_OPACITY };

    protected:
        BaseElement(const BaseElement& other);
        BaseElement(BaseElement&& other) noexcept;
        BaseElement& operator=(const BaseElement& other);
        BaseElement& operator=(BaseElement&& other) noexcept;

        [[nodiscard]] std::string FormatHeader() const;

    public:
        BaseElement();
        BaseElement(std::string_view name, double x = 0.0, double y = 0.0);
        virtual ~BaseElement() noexcept;

        [[nodiscard]] static int NextId()
        {
            return ++m_lastId;
        }

        [[nodiscard]] static int GetCreatedCount()
        {
            return m_lastId;
        }

        [[nodiscard]] std::string GetKind() const;
        [[nodiscard]] virtual bool IsReady() const = 0;
        [[nodiscard]] virtual std::unique_ptr<BaseElement> Clone() const = 0;
        [[nodiscard]] virtual std::string Describe() const;

        [[nodiscard]] int GetId() const
        {
            return m_id;
        }

        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        [[nodiscard]] double GetX() const
        {
            return m_x;
        }

        [[nodiscard]] double GetY() const
        {
            return m_y;
        }

        [[nodiscard]] double GetOpacity() const
        {
            return m_opacity;
        }

        void MoveBy(double dx, double dy);
        void SetOpacity(double opacity);
        void AlignWith(const BaseElement& other);
        void ReportTo(const Project& project) const;
    };

    std::ostream& operator<<(std::ostream& out, const BaseElement& element);
}
