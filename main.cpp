#include "base_element.hpp"
#include "exceptions.hpp"
#include "guide_line.hpp"
#include "i_interpolator.hpp"
#include "i_scalable.hpp"
#include "image.hpp"
#include "interpolators.hpp"
#include "project.hpp"
#include "source_file.hpp"
#include "text_element.hpp"

#include <exception>
#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    void ApplyZoom(motion::IScalable& target, double factor)
    {
        target.Scale(factor);
        std::cout << "  [ApplyZoom] новый масштаб = " << target.GetScale() << "\n";
    }

    void TryScaleElement(motion::BaseElement& element, double factor)
    {
        if (auto* scalable = dynamic_cast<motion::IScalable*>(&element))
        {
            scalable->Scale(factor);
            std::cout << "  [dynamic_cast] '" << element.GetName()
                      << "' масштабирован, масштаб = " << scalable->GetScale() << "\n";
        }
        else
        {
            std::cout << "  [dynamic_cast] '" << element.GetName()
                      << "' не реализует IScalable — масштабирование недоступно\n";
        }
    }

    void PrintProgressSamples(const motion::Project& project)
    {
        std::cout << "  [" << project.GetInterpolatorName() << "] ";
        for (double t : { 0.0, 0.25, 0.5, 0.75, 1.0 })
        {
            std::cout << "t=" << std::fixed << std::setprecision(2) << t
                      << " -> " << project.EvaluateProgress(t) << "  ";
        }
        std::cout << "\n";
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << "=== 1. Интерфейс IScalable и множественное наследование ===\n";
    auto logoSource = std::make_shared<motion::SourceFile>("assets/promo/logo.png", true);
    motion::Image logo{ "logo_main", logoSource, 100.0, 50.0 };
    motion::TextElement title{ "title_sale", "SALE 50%", "Roboto", 48, 300.0, 200.0 };
    ApplyZoom(logo, 1.5);
    ApplyZoom(title, 2.0);
    std::cout << "  " << logo.Describe() << "\n";
    std::cout << "  " << title.Describe() << "\n";

    std::cout << "\n=== 2. Раннее (GetKind) и позднее (Describe) связывание ===\n";
    {
        std::vector<std::unique_ptr<motion::BaseElement>> scene;
        scene.push_back(std::make_unique<motion::Image>("banner", logoSource, 0.0, 0.0));
        scene.push_back(std::make_unique<motion::TextElement>("subtitle", "Акция", "Inter", 32, 0.0, 80.0));
        scene.push_back(std::make_unique<motion::GuideLine>("center_h", true, 540.0));

        for (const auto& elem : scene)
        {
            std::cout << "  GetKind() (раннее):  " << elem->GetKind() << "\n";
            std::cout << "  Describe() (позднее): " << elem->Describe() << "\n";
        }

        std::cout << "\n  Напрямую через ссылку на конкретный тип:\n";
        motion::GuideLine directGuide{ "margin_v", false, 120.0 };
        std::cout << "  directGuide.GetKind() = " << directGuide.GetKind() << "\n";

        std::cout << "\n=== 3. Проверка типа во время выполнения (dynamic_cast) ===\n";
        for (const auto& elem : scene)
        {
            TryScaleElement(*elem, 1.25);
        }
    }

    std::cout << "\n=== 4. Динамическое конфигурирование поведения (IInterpolator) ===\n";
    motion::Project project{ "promo", 1920, 1080, 30, 4, std::make_unique<motion::LinearInterpolator>() };
    PrintProgressSamples(project);
    project.SetInterpolator(std::make_unique<motion::EaseInOutInterpolator>());
    PrintProgressSamples(project);

    std::cout << "\n=== 5. Исключения (try / catch по const&, от частного к общему) ===\n";
    auto posterSource = std::make_shared<motion::SourceFile>("assets/promo/poster.png", true);
    project.AddElement(std::make_unique<motion::Image>("poster", posterSource, 20.0, 20.0));
    project.AddElement(std::make_unique<motion::TextElement>("headline", "Старт", "Inter", 40, 20.0, 120.0));

    // Успешные действия
    try
    {
        project.SetElementOpacity("poster", 75.0);
        project.Export();
    }
    catch (const motion::ProjectNotReadyError& error)
    {
        std::cout << "  [catch ProjectNotReadyError] " << error.what() << "\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "  [catch std::exception] " << error.what() << "\n";
    }

    // Ошибка прозрачности (std::logic_error)
    try
    {
        project.SetElementOpacity("poster", 150.0);
    }
    catch (const motion::InvalidOpacityError& error)
    {
        std::cout << "  [catch InvalidOpacityError] " << error.what() << "\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "  [catch std::exception] " << error.what() << "\n";
    }

    // Ошибка масштаба (std::logic_error)
    try
    {
        ApplyZoom(logo, -0.5);
    }
    catch (const motion::InvalidScaleError& error)
    {
        std::cout << "  [catch InvalidScaleError] " << error.what() << "\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "  [catch std::exception] " << error.what() << "\n";
    }

    // Ошибка экспорта при недоступном ресурсе (std::runtime_error)
    posterSource->MarkMissing();
    try
    {
        project.Export();
    }
    catch (const motion::ProjectNotReadyError& error)
    {
        std::cout << "  [catch ProjectNotReadyError] " << error.what() << "\n";
    }
    catch (const std::exception& error)
    {
        std::cout << "  [catch std::exception] " << error.what() << "\n";
    }

    std::cout << "\n-- завершение программы --\n";
    return 0;
}
