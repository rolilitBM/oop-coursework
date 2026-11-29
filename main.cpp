#include "base_element.hpp"
#include "image.hpp"
#include "project.hpp"
#include "source_file.hpp"
#include "text_element.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    void DemoStrings(const std::string& assetPath)
    {
        std::cout << "  Исходный путь: " << assetPath << "\n";

        
        const std::size_t slashPos = assetPath.rfind('/');
        const std::size_t dotPos = assetPath.rfind('.');

        
        const std::string fileName = (slashPos != std::string::npos) ? assetPath.substr(slashPos + 1) : assetPath;
        const std::string ext = (dotPos != std::string::npos) ? assetPath.substr(dotPos + 1) : "";

        
        std::string label = "Ресурс: " + fileName;
        label += " [формат: " + ext + "]";

        const bool isPng = (ext == "png");

        std::cout << "  " << label << "\n";
        std::cout << "  Формат PNG (ext == \"png\"): " << (isPng ? "да" : "нет") << "\n";
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    using namespace motion;

    std::cout << "=== 1. Полиморфный массив std::unique_ptr<BaseElement> + переопределение + static ===\n";
    {
        auto logoFile = std::make_shared<SourceFile>("assets/promo/logo.png");

        std::array<std::unique_ptr<BaseElement>, 2> scene;
        scene[0] = std::make_unique<Image>("logo_main", logoFile, 100, 50);
        scene[1] = std::make_unique<TextElement>("title_sale", "SALE 50%", "Roboto", 48, 300, 200);

        for (const std::unique_ptr<BaseElement>& element : scene)
        {
            std::cout << "  " << element->Describe()
                      << " | IsReady=" << (element->IsReady() ? "true" : "false") << "\n";
        }
        std::cout << "  Всего создано элементов (BaseElement::GetCreatedCount): "
                  << BaseElement::GetCreatedCount() << "\n";
        std::cout << "-- выход из блока: виртуальный деструктор через unique_ptr<BaseElement>\n";
    }

    std::cout << "\n=== 2. Конструкторы: по умолчанию, с параметрами, копирования, перемещения ===\n";
    {
        auto bgFile = std::make_shared<SourceFile>("bg.png");
        Image defaultImg;
        Image paramImg{ "hero", bgFile, 10, 20 };
        Image copiedImg{ paramImg };
        Image movedImg{ std::move(copiedImg) };
        std::cout << "  movedImg: " << movedImg.Describe() << "\n";
        std::cout << "-- выход из блока конструкторов\n";
    }

    std::cout << "\n=== 3. Поверхностная и глубокая копия + Clone() ===\n";
    {
        auto sharedFile = std::make_shared<SourceFile>("banner_v1.png");
        Image original{ "banner", sharedFile, 0, 0 };

        std::cout << "-- поверхностная копия (делит shared_ptr<SourceFile> с оригиналом)\n";
        Image shallow = original.ShallowCopy();
        shallow.RenameSource("banner_v2.png");
        std::cout << "  original: " << original.Describe() << "\n";
        std::cout << "  shallow:  " << shallow.Describe() << "\n";

        std::cout << "-- глубокая копия (конструктор копирования создаёт свой SourceFile)\n";
        Image deep{ original };
        deep.RenameSource("banner_deep.png");
        std::cout << "  original: " << original.Describe() << "\n";
        std::cout << "  deep:     " << deep.Describe() << "\n";

        std::cout << "-- полиморфное клонирование через базовый класс Clone()\n";
        std::unique_ptr<BaseElement> basePtr = std::make_unique<TextElement>("sub", "Акция", "Inter", 32, 0, 80);
        std::unique_ptr<BaseElement> clonedPtr = basePtr->Clone();
        std::cout << "  оригинал: " << basePtr->Describe() << "\n";
        std::cout << "  клон:     " << clonedPtr->Describe() << "\n";
    }

    std::cout << "\n=== 4. Использование this (самоприсваивание, возврат *this, передача *this) ===\n";
    {
        auto fileA = std::make_shared<SourceFile>("icon_a.png");
        auto fileB = std::make_shared<SourceFile>("icon_b.png");
        Image imgA{ "icon_a", fileA, 1, 2 };
        Image imgB{ "icon_b", fileB, 3, 4 };
        Image imgC;

        
        Image& selfRef = imgA;
        imgA = selfRef;

        
        imgC = imgB = imgA;
        std::cout << "  после imgC = imgB = imgA -> " << imgC.Describe() << "\n";

        
        Project promo{ "promo", 1920, 1080, 30, 4 };
        imgA.ReportTo(promo);

        promo.AddElement(std::make_unique<Image>("logo_layer", fileA, 10, 10));
        promo.AddElement(std::make_unique<TextElement>("caption", "Новинка", "Arial", 36, 50, 90));
        promo.Describe();
        promo.Export();
    }

    std::cout << "\n=== 5. Работа со строками std::string ===\n";
    DemoStrings("assets/promo/logo_main.png");

    std::cout << "\n=== Итого создано элементов за запуск: " << BaseElement::GetCreatedCount() << " ===\n";
    return 0;
}
