#include "base_element.hpp"
#include "duration.hpp"
#include "guide_line.hpp"
#include "i_scalable.hpp"
#include "image.hpp"
#include "interpolators.hpp"
#include "layer_group.hpp"
#include "math_utils.hpp"
#include "project.hpp"
#include "source_file.hpp"
#include "text_element.hpp"

#include <iostream>
#include <memory>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << std::boolalpha;

    std::cout << "=== 1. Перегрузка методов Project::FindElement (по имени и по ID) ===\n";
    motion::Project project{ "promo", 1920, 1080, 30, 4, std::make_unique<motion::LinearInterpolator>() };
    auto logoSource = std::make_shared<motion::SourceFile>("assets/promo/logo.png", true);
    auto logoElem = std::make_unique<motion::Image>("logo_main", logoSource, 100.0, 50.0);
    const int logoId = logoElem->GetId();
    project.AddElement(std::move(logoElem));
    project.AddElement(std::make_unique<motion::TextElement>("title_sale", "SALE 50%", "Roboto", 48, 300.0, 200.0));
    project.AddElement(std::make_unique<motion::GuideLine>("center_h", true, 540.0));

    if (const motion::BaseElement* byName = project.FindElement("title_sale"))
    {
        std::cout << "  Поиск по имени 'title_sale': " << *byName << "\n";
    }
    if (const motion::BaseElement* byId = project.FindElement(logoId))
    {
        std::cout << "  Поиск по ID " << logoId << ": " << *byId << "\n";
    }
    std::cout << "  Поиск несуществующего 'ghost': " << (project.FindElement("ghost") == nullptr) << "\n";

    std::cout << "\n=== 2. Перегрузка операторов и friend operator<< (Duration) ===\n";
    const motion::Duration intro{ 1, 500 };
    const motion::Duration scene{ 2, 250 };
    motion::Duration total = intro + scene * 2;
    total += motion::Duration{ 0, 750 };
    const motion::Duration mirrored = 2 * intro;

    std::cout << "  intro    = " << intro << "\n";
    std::cout << "  scene    = " << scene << "\n";
    std::cout << "  2*intro  = " << mirrored << "\n";
    std::cout << "  total    = " << total << "\n";
    std::cout << "  intro < scene:  " << (intro < scene) << "\n";
    std::cout << "  intro == Duration(1, 500): " << (intro == motion::Duration{ 1, 500 }) << "\n";
    std::cout << "  intro != scene: " << (intro != scene) << "\n";

    std::cout << "\n=== 3. Сравнение и вывод иерархии (TextElement::operator== и operator<<) ===\n";
    motion::TextElement t1{ "t1", "SALE", "Roboto", 48 };
    motion::TextElement t2{ "t2", "SALE", "Roboto", 48 };
    motion::TextElement t3{ "t3", "NEW", "Roboto", 48 };
    std::cout << "  t1 == t2: " << (t1 == t2) << "\n";
    std::cout << "  t1 != t3: " << (t1 != t3) << "\n";
    const motion::BaseElement& baseRef = t1;
    std::cout << "  Вывод через BaseElement&: " << baseRef << "\n";

    std::cout << "\n=== 4. Шаблонная функция Lerp<T> с концептом Numeric ===\n";
    std::cout << "  Lerp<int>(0, 100, 0.25)        = " << motion::Lerp(0, 100, 0.25) << "\n";
    std::cout << "  Lerp<double>(1.5, 5.5, 0.50)   = " << motion::Lerp(1.5, 5.5, 0.50) << "\n";
    // Недопустимые вызовы (не удовлетворяют концепту Numeric):
    // std::cout << motion::Lerp(std::string{ "a" }, std::string{ "b" }, 0.5) << "\n";
    // std::cout << motion::Lerp(intro, scene, 0.5) << "\n";

    std::cout << "\n=== 5. Шаблонный класс LayerGroup<T> с концептом std::derived_from<T, IScalable> ===\n";
    motion::LayerGroup<motion::Image> images{ "Изображения" };
    images.Add(std::make_unique<motion::Image>("bg", logoSource, 0.0, 0.0));
    images.Add(std::make_unique<motion::Image>("icon", logoSource, 10.0, 10.0));
    images.ScaleAll(1.5);
    std::cout << "  images[0] (тип Image&, без dynamic_cast): " << images[0] << "\n";

    motion::LayerGroup<motion::TextElement> texts{ "Тексты" };
    texts.Add(std::make_unique<motion::TextElement>("headline", "Привет", "Inter", 36));
    texts.ScaleAll(2.0);
    std::cout << "  texts[0]  (тип TextElement&): " << texts[0] << "\n";

    motion::LayerGroup<motion::IScalable> allScalable{ "Все масштабируемые" };
    allScalable.TakeAll(images); // шаблонный метод: U = Image
    allScalable.TakeAll(texts);  // шаблонный метод: U = TextElement
    std::cout << "  allScalable.Size() = " << allScalable.Size()
              << ", images.Size() = " << images.Size()
              << ", texts.Size() = " << texts.Size() << "\n";

    // Недопустимое инстанцирование (GuideLine не реализует IScalable):
    // motion::LayerGroup<motion::GuideLine> guides{ "Направляющие" };

    std::cout << "\n-- завершение программы --\n";
    return 0;
}
