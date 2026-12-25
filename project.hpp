#pragma once

#include "base_element.hpp"
#include "i_interpolator.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace motion
{
    class Project
    {
    private:
        static constexpr auto BASE_NAME = "untitled";
        static constexpr int DEFAULT_WIDTH = 1920;
        static constexpr int DEFAULT_HEIGHT = 1080;
        static constexpr int DEFAULT_FPS = 30;
        static constexpr int DEFAULT_DURATION = 4;

        std::string m_name{ BASE_NAME };
        int m_width{ DEFAULT_WIDTH };
        int m_height{ DEFAULT_HEIGHT };
        int m_fps{ DEFAULT_FPS };
        int m_durationSec{ DEFAULT_DURATION };
        double m_minVisibleOpacity{ 50.0 };
        std::vector<std::unique_ptr<BaseElement>> m_elements{};
        std::unique_ptr<IInterpolator> m_interpolator{};

        [[nodiscard]] int FindElementIndex(std::string_view name) const;

    public:
        Project(std::string_view name, int width, int height, int fps, int durationSec,
                std::unique_ptr<IInterpolator> interpolator = nullptr);

        Project() = delete;
        Project(const Project&) = delete;
        Project(Project&&) = delete;
        Project& operator=(const Project&) = delete;
        Project& operator=(Project&&) = delete;
        ~Project() noexcept;

        [[nodiscard]] int GetFrameCount() const
        {
            return m_fps * m_durationSec;
        }

        void SetInterpolator(std::unique_ptr<IInterpolator> interpolator);
        [[nodiscard]] std::string_view GetInterpolatorName() const;
        [[nodiscard]] double EvaluateProgress(double t) const;

        void AddElement(std::unique_ptr<BaseElement> element);
        [[nodiscard]] const BaseElement* FindElement(std::string_view name) const;
        [[nodiscard]] const BaseElement* FindElement(int id) const;
        bool MoveElement(std::string_view name, double dx, double dy);
        bool SetElementOpacity(std::string_view name, double opacity);

        void InspectElement(const BaseElement& element) const;
        [[nodiscard]] long long CountVisibleElements() const;
        void Export() const;
        void Describe() const;
    };
}
