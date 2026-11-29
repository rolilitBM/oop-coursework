#include "project.hpp"

#include <iostream>
#include <utility>

namespace motion
{
    Project::Project(std::string_view name, int width, int height, int fps, int durationSec)
        : m_name{ name }
        , m_width{ width }
        , m_height{ height }
        , m_fps{ fps }
        , m_durationSec{ durationSec }
    {
        if (m_width <= 0 || m_height <= 0 || m_fps <= 0 || m_durationSec <= 0)
        {
            std::cout << "  [Project] ОШИБКА: недопустимые параметры, используются значения по умолчанию\n";
            m_width = DEFAULT_WIDTH;
            m_height = DEFAULT_HEIGHT;
            m_fps = DEFAULT_FPS;
            m_durationSec = DEFAULT_DURATION;
        }

        std::cout << "  [Project] создано: " << m_name << "\n";
    }

    Project::~Project()
    {
        std::cout << "  [Project] УНИЧТОЖЕНО: " << m_name << "\n";
    }

    int Project::FindElement(std::string_view name) const
    {
        for (size_t i = 0; i < m_elements.size(); ++i)
        {
            if (m_elements[i]->GetName() == name)
            {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

    void Project::AddElement(std::unique_ptr<BaseElement> element)
    {
        if (element)
        {
            m_elements.push_back(std::move(element));
        }
    }

    bool Project::MoveElement(std::string_view name, double dx, double dy)
    {
        const int index = FindElement(name);
        if (index < 0)
        {
            std::cout << "  [Project] элемент не найден: " << name << "\n";
            return false;
        }

        m_elements[index]->MoveBy(dx, dy);
        return true;
    }

    bool Project::SetElementOpacity(std::string_view name, double opacity)
    {
        const int index = FindElement(name);
        if (index < 0)
        {
            std::cout << "  [Project] элемент не найден: " << name << "\n";
            return false;
        }

        return m_elements[index]->SetOpacity(opacity);
    }

    void Project::InspectElement(const BaseElement& element) const
    {
        std::cout << "  [Project:" << m_name << "] проверка элемента -> " << element.Describe()
                  << " | готов=" << (element.IsReady() ? "да" : "нет") << "\n";
    }

    bool Project::Export() const
    {
        for (const std::unique_ptr<BaseElement>& element : m_elements)
        {
            if (!element->IsReady())
            {
                std::cout << "  [Project] ЭКСПОРТ ОТКЛОНЕН: элемент '" << element->GetName()
                          << "' не готов к экспорту\n";
                return false;
            }
        }

        std::cout << "  [Project] экспортировано кадров: " << GetFrameCount() << " (" << m_width << "x" << m_height
                  << ", " << m_fps << " кадров/с)\n";
        return true;
    }

    void Project::Describe() const
    {
        std::cout << "  [Project] " << m_name << " " << m_width << "x" << m_height << ", " << m_fps << " кадров/с, "
                  << m_durationSec << " с, элементов: " << m_elements.size() << "\n";

        for (const std::unique_ptr<BaseElement>& element : m_elements)
        {
            std::cout << "    " << element->Describe() << "\n";
        }
    }
}
