#include "project.hpp"
#include "exceptions.hpp"
#include "interpolators.hpp"

#include <algorithm>
#include <iostream>
#include <utility>

namespace motion
{
    Project::Project(std::string_view name, int width, int height, int fps, int durationSec,
                     std::unique_ptr<IInterpolator> interpolator)
        : m_name{ name }
        , m_width{ width }
        , m_height{ height }
        , m_fps{ fps }
        , m_durationSec{ durationSec }
        , m_interpolator{ interpolator ? std::move(interpolator) : std::make_unique<LinearInterpolator>() }
    {
        if (m_width <= 0 || m_height <= 0 || m_fps <= 0 || m_durationSec <= 0)
        {
            std::cout << "  [Project] ОШИБКА: недопустимые параметры, используются значения по умолчанию\n";
            m_width = DEFAULT_WIDTH;
            m_height = DEFAULT_HEIGHT;
            m_fps = DEFAULT_FPS;
            m_durationSec = DEFAULT_DURATION;
        }

        std::cout << "  [Project] создано: " << m_name << " (интерполятор: "
                  << m_interpolator->GetName() << ")\n";
    }

    Project::~Project() noexcept
    {
        std::cout << "  [Project] УНИЧТОЖЕНО: " << m_name << "\n";
    }

    void Project::SetInterpolator(std::unique_ptr<IInterpolator> interpolator)
    {
        if (interpolator)
        {
            m_interpolator = std::move(interpolator);
            std::cout << "  [Project] интерполятор изменён на: " << m_interpolator->GetName() << "\n";
        }
    }

    std::string_view Project::GetInterpolatorName() const
    {
        return m_interpolator->GetName();
    }

    double Project::EvaluateProgress(double t) const
    {
        return m_interpolator->Evaluate(t);
    }

    int Project::FindElementIndex(std::string_view name) const
    {
        auto it = std::ranges::find_if(m_elements, [name](const std::unique_ptr<BaseElement>& element) {
            return element->GetName() == name;
        });
        return it != m_elements.end() ? static_cast<int>(it - m_elements.begin()) : -1;
    }

    const BaseElement* Project::FindElement(std::string_view name) const
    {
        const int index = FindElementIndex(name);
        return index >= 0 ? m_elements[index].get() : nullptr;
    }

    const BaseElement* Project::FindElement(int id) const
    {
        auto it = std::ranges::find_if(m_elements, [id](const std::unique_ptr<BaseElement>& element) {
            return element->GetId() == id;
        });
        return it != m_elements.end() ? it->get() : nullptr;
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
        const int index = FindElementIndex(name);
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
        const int index = FindElementIndex(name);
        if (index < 0)
        {
            std::cout << "  [Project] элемент не найден: " << name << "\n";
            return false;
        }

        m_elements[index]->SetOpacity(opacity);
        return true;
    }

    void Project::InspectElement(const BaseElement& element) const
    {
        std::cout << "  [Project:" << m_name << "] проверка элемента -> " << element.Describe()
                  << " | готов=" << (element.IsReady() ? "да" : "нет") << "\n";
    }

    long long Project::CountVisibleElements() const
    {
        return std::ranges::count_if(m_elements, [this](const std::unique_ptr<BaseElement>& element) {
            return element->GetOpacity() >= m_minVisibleOpacity;
        });
    }

    void Project::Export() const
    {
        auto notReady = std::ranges::find_if(m_elements, [](const std::unique_ptr<BaseElement>& element) {
            return !element->IsReady();
        });
        if (notReady != m_elements.end())
        {
            throw ProjectNotReadyError{ (*notReady)->GetName() };
        }

        std::cout << "  [Project] экспортировано кадров: " << GetFrameCount() << " (" << m_width << "x" << m_height
                  << ", " << m_fps << " кадров/с, интерполятор: " << m_interpolator->GetName() << ")\n";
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
