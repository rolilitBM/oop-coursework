#include "base_element.hpp"
#include "project.hpp"

#include <iostream>
#include <sstream>
#include <utility>

namespace motion
{
    BaseElement::BaseElement()
        : m_id{ NextId() }
    {
        std::cout << "  [BaseElement] создан по умолчанию: #" << m_id << " " << m_name << "\n";
    }

    BaseElement::BaseElement(std::string_view name, double x, double y)
        : m_id{ NextId() }
        , m_name{ name }
        , m_x{ x }
        , m_y{ y }
    {
        std::cout << "  [BaseElement] создан: #" << m_id << " " << m_name << "\n";
    }

    BaseElement::BaseElement(const BaseElement& other)
        : m_id{ NextId() }
        , m_name{ other.m_name }
        , m_x{ other.m_x }
        , m_y{ other.m_y }
        , m_opacity{ other.m_opacity }
    {
        std::cout << "  [BaseElement] скопирован: #" << m_id << " " << m_name << "\n";
    }

    BaseElement::BaseElement(BaseElement&& other)
        : m_id{ other.m_id }
        , m_name{ std::move(other.m_name) }
        , m_x{ other.m_x }
        , m_y{ other.m_y }
        , m_opacity{ other.m_opacity }
    {
        other.m_id = 0;
        std::cout << "  [BaseElement] перемещён: #" << m_id << " " << m_name << "\n";
    }

    BaseElement& BaseElement::operator=(const BaseElement& other)
    {
        if (this == &other)
        {
            return *this;
        }

        m_name = other.m_name;
        m_x = other.m_x;
        m_y = other.m_y;
        m_opacity = other.m_opacity;
        return *this;
    }

    BaseElement& BaseElement::operator=(BaseElement&& other)
    {
        if (this == &other)
        {
            return *this;
        }

        m_id = other.m_id;
        m_name = std::move(other.m_name);
        m_x = other.m_x;
        m_y = other.m_y;
        m_opacity = other.m_opacity;
        other.m_id = 0;
        return *this;
    }

    BaseElement::~BaseElement()
    {
        std::cout << "  [BaseElement] УНИЧТОЖЕН: #" << m_id << " " << m_name << "\n";
    }

    std::string BaseElement::FormatHeader() const
    {
        std::ostringstream oss;
        oss << "[#" << m_id << "] " << m_name << " (x=" << m_x << ", y=" << m_y
            << ", прозрачность=" << m_opacity << "%)";
        return oss.str();
    }

    std::string BaseElement::Describe() const
    {
        return "Элемент " + FormatHeader();
    }

    void BaseElement::MoveBy(double dx, double dy)
    {
        m_x += dx;
        m_y += dy;
    }

    bool BaseElement::SetOpacity(double opacity)
    {
        if (opacity < MIN_OPACITY || opacity > MAX_OPACITY)
        {
            std::cout << "  [BaseElement] ОШИБКА: прозрачность " << opacity
                      << " вне диапазона 0..100, отклонено (" << m_name << ")\n";
            return false;
        }

        m_opacity = opacity;
        return true;
    }

    void BaseElement::AlignWith(const BaseElement& other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
    }

    void BaseElement::ReportTo(const Project& project) const
    {
        project.InspectElement(*this);
    }
}
