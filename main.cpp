#include "animation_tools.hpp"
#include "base_element.hpp"
#include "duration.hpp"
#include "guide_line.hpp"
#include "image.hpp"
#include "interpolators.hpp"
#include "project.hpp"
#include "source_file.hpp"
#include "text_element.hpp"

#include <algorithm>
#include <array>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << std::boolalpha;

    std::cout << "=== 1. Контейнеры STL: array, vector, list, map, span ===\n";
    const std::array<motion::Duration, 3> presets{
        motion::Duration{ 0, 500 },
        motion::Duration{ 1, 500 },
        motion::Duration{ 3, 0 }
    };
    std::cout << "  std::array (пресеты): всего " << motion::TotalDuration(presets)
              << ", первые 2: " << motion::TotalDuration(std::span{ presets }.first(2)) << "\n";

    // Полиморфный std::vector<std::unique_ptr<BaseElement>>
    motion::Project project{ "promo", 1920, 1080, 30, 4, std::make_unique<motion::LinearInterpolator>() };
    auto logoSource = std::make_shared<motion::SourceFile>("assets/promo/logo.png", true);
    project.AddElement(std::make_unique<motion::Image>("logo_main", logoSource, 100.0, 50.0));
    project.AddElement(std::make_unique<motion::TextElement>("title_sale", "SALE 50%", "Roboto", 48, 300.0, 200.0));
    project.AddElement(std::make_unique<motion::GuideLine>("center_h", true, 540.0));
    project.SetElementOpacity("center_h", 25.0);
    std::cout << "  Project::CountVisibleElements() [this]: " << project.CountVisibleElements() << "\n";

    // std::list — очередь задач рендера
    std::list<std::string> renderQueue{ "render_bg", "render_logo", "render_title", "render_outro" };
    auto foundTask = std::ranges::find(renderQueue, std::string{ "render_logo" });
    if (foundTask != renderQueue.end())
    {
        std::cout << "  std::find в list: найдена задача '" << *foundTask << "'\n";
        renderQueue.erase(foundTask);
    }

    // std::map — метки времени по имени (обход по алфавиту)
    std::map<std::string, motion::Duration> markers{
        { "outro", motion::Duration{ 3, 500 } },
        { "intro", motion::Duration{ 0, 500 } },
        { "peak",  motion::Duration{ 2, 0 } }
    };
    std::cout << "  std::map (метки по алфавиту): ";
    for (const auto& [name, time] : markers)
    {
        std::cout << name << "=" << time << "  ";
    }
    std::cout << "\n";

    std::cout << "\n=== 2. Алгоритмы STL и представления std::views ===\n";
    std::vector<motion::Keyframe> keyframes{
        { "intro",  motion::Duration{ 1, 500 }, 100.0, true },
        { "banner", motion::Duration{ 3, 200 }, 90.0,  false },
        { "badge",  motion::Duration{ 0, 800 }, 60.0,  false },
        { "outro",  motion::Duration{ 2, 0 },   100.0, true }
    };

    auto shortest = std::ranges::min_element(keyframes, {}, &motion::Keyframe::duration);
    auto longest = std::ranges::max_element(keyframes, {}, &motion::Keyframe::duration);
    std::cout << "  min_element: " << shortest->name << " (" << shortest->duration << ")\n";
    std::cout << "  max_element: " << longest->name << " (" << longest->duration << ")\n";

    auto firstPending = std::ranges::find_if(keyframes, [](const motion::Keyframe& k) { return !k.rendered; });
    if (firstPending != keyframes.end())
    {
        std::cout << "  find_if (первый не готов): " << firstPending->name << "\n";
    }

    const bool hasPending = std::ranges::any_of(keyframes, [](const motion::Keyframe& k) { return !k.rendered; });
    std::cout << "  any_of (есть неотрендеренные): " << hasPending << "\n";

    // copy и copy_if
    std::vector<motion::Keyframe> archive;
    std::ranges::copy(keyframes, std::back_inserter(archive));
    std::vector<motion::Keyframe> pending;
    std::ranges::copy_if(keyframes, std::back_inserter(pending), [](const motion::Keyframe& k) { return !k.rendered; });
    std::cout << "  copy (архив): " << archive.size() << ", copy_if (в очереди): " << pending.size() << "\n";

    // transform + std::span
    std::vector<motion::Duration> durations;
    std::ranges::transform(keyframes, std::back_inserter(durations), [](const motion::Keyframe& k) { return k.duration; });
    std::cout << "  transform -> TotalDuration (std::span на vector): " << motion::TotalDuration(durations) << "\n";

    // views::filter + views::transform (ленивый конвейер)
    auto longNames = keyframes
        | std::views::filter([](const motion::Keyframe& k) { return k.duration >= motion::Duration{ 1, 500 }; })
        | std::views::transform([](const motion::Keyframe& k) { return k.name; });
    std::cout << "  views::filter | views::transform (>= 1.5 с): ";
    for (const auto& name : longNames)
    {
        std::cout << name << " ";
    }
    std::cout << "\n";

    // sort по длительности
    std::ranges::sort(keyframes, [](const motion::Keyframe& a, const motion::Keyframe& b) {
        return a.duration < b.duration;
    });
    std::cout << "  sort (по длительности): ";
    for (const auto& k : keyframes)
    {
        std::cout << k.name << "(" << k.duration << ") ";
    }
    std::cout << "\n";

    // remove_if + erase
    auto removed = std::ranges::remove_if(keyframes, [](const motion::Keyframe& k) { return k.rendered; });
    keyframes.erase(removed.begin(), removed.end());
    std::cout << "  remove_if + erase (убраны готовые), осталось: " << keyframes.size() << "\n";

    // std::erase (аналог remove + erase для значения)
    std::erase(renderQueue, std::string{ "render_outro" });
    std::cout << "  std::erase в list, осталось задач: " << renderQueue.size() << "\n";

    std::cout << "\n=== 3. std::variant + std::visit (события анимации) ===\n";
    std::vector<motion::AnimationAction> actions{
        motion::FadeAction{ 0.0, motion::Duration{ 0, 800 } },
        motion::MoveAction{ 120.0, -40.0, motion::Duration{ 1, 200 } },
        motion::WaitAction{ motion::Duration{ 0, 500 } }
    };
    for (const auto& action : actions)
    {
        std::visit(motion::Overloaded{
            [](const motion::FadeAction& a) {
                std::cout << "  Fade -> прозрачность " << a.targetOpacity << "% за " << a.duration << "\n";
            },
            [](const motion::MoveAction& a) {
                std::cout << "  Move -> (" << a.dx << ", " << a.dy << ") за " << a.duration << "\n";
            },
            [](const motion::WaitAction& a) {
                std::cout << "  Wait -> пауза " << a.duration << "\n";
            }
        }, action);
    }

    // Обобщённая лямбда в std::visit
    motion::Duration actionsTotal{};
    for (const auto& action : actions)
    {
        std::visit([&actionsTotal](const auto& concrete) {
            actionsTotal += concrete.duration;
        }, action);
    }
    std::cout << "  Суммарная длительность (обобщённая лямбда в std::visit): " << actionsTotal << "\n";

    std::cout << "\n=== 4. Захват переменных по значению и по ссылке ===\n";
    motion::Duration limit{ 1, 0 };
    auto byValue = [limit](const motion::Keyframe& k) { return k.duration > limit; };
    auto byRef = [&limit](const motion::Keyframe& k) { return k.duration > limit; };
    limit = motion::Duration{ 2, 0 };
    std::cout << "  По значению (limit=1.0 с): " << std::ranges::count_if(archive, byValue) << "\n";
    std::cout << "  По ссылке   (limit=2.0 с): " << std::ranges::count_if(archive, byRef) << "\n";

    std::cout << "\n=== 5. std::function в поле (EasingRunner) ===\n";
    motion::EasingRunner runner{ [](double t) { return t; } };
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Linear(0.50)    = " << runner.Run(0.5) << "\n";
    runner.SetCurve([](double t) { return t * t; });
    std::cout << "  EaseIn(0.50)    = " << runner.Run(0.5) << "\n";
    runner.SetCurve([](double t) { return 1.0 - (1.0 - t) * (1.0 - t); });
    std::cout << "  EaseOut(0.50)   = " << runner.Run(0.5) << "\n";

    std::cout << "\n=== 6. Обобщённая лямбда для вывода разных контейнеров ===\n";
    auto printAll = [](const auto& container) {
        for (const auto& item : container)
        {
            std::cout << item << "; ";
        }
        std::cout << "\n";
    };
    std::cout << "  durations (vector): ";
    printAll(durations);
    std::cout << "  renderQueue (list): ";
    printAll(renderQueue);

    std::cout << "\n-- завершение программы --\n";
    return 0;
}
