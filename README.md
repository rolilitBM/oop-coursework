# Курсовая работа / Лабораторная работа № 7: Контейнеры, алгоритмы и лямбда-функции (C++20 и C#)

**Тема курсовой работы:** Проектирование и разработка графического движка 2D-анимации и интерполяции ключевых кадров.  
**Тема ЛР 7:** Контейнеры STL (`array`, `vector`, `list`, `map`, `span`), алгоритмы и `std::views`, `std::variant`/`std::visit`, лямбды и захваты, `std::function`, обобщённые лямбды; коллекции .NET и LINQ в C#.

## Структура проекта

### Часть 1 — C++20 (корень репозитория)
Пространство имён `motion` (стандарт **C++20**, без `new`/`delete`):
- `animation_tools.hpp` — структура `Keyframe`, `AnimationAction` (`std::variant<FadeAction, MoveAction, WaitAction>`), шаблон `Overloaded`, `TotalDuration(std::span<const Duration>)`, класс `EasingRunner` с полем `std::function<double(double)>`;
- `project.hpp` / `project.cpp` — поиск и проверка элементов в `std::vector<std::unique_ptr<BaseElement>>` переведены на `std::ranges::find_if`; добавлен `CountVisibleElements()` с захватом `[this]`;
- `main.cpp` — демонстрация всех контейнеров, алгоритмов, `std::views`, `std::variant`, захватов `[limit]`/`[&limit]`/`[this]`, `std::function` и обобщённых лямбд.

#### Сборка и запуск C++20 из командной строки
Через CMake (MSVC / Visual Studio, флаг `/std:c++20` через `CMAKE_CXX_STANDARD 20`):
```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/oop_coursework.exe
```
Напрямую через MSVC (`cl`):
```cmd
cl /std:c++20 /EHsc /utf-8 main.cpp base_element.cpp image.cpp text_element.cpp guide_line.cpp interpolators.cpp project.cpp source_file.cpp /Fe:oop_coursework.exe
oop_coursework.exe
```
Или напрямую через `g++`:
```bash
g++ -std=c++20 -Wall -Wextra main.cpp base_element.cpp image.cpp text_element.cpp guide_line.cpp interpolators.cpp project.cpp source_file.cpp -o oop_coursework
./oop_coursework
```

### Часть 2 — C# (`csharp/`)
Аналоги на C# (.NET 9):
- `AnimationTools.cs` — `Keyframe`, `abstract record AnimationAction` с наследниками `FadeAction`/`MoveAction`/`WaitAction`, `EasingRunner` (`Func<double, double>`), `TotalDuration(ReadOnlySpan<Duration>)` и обобщённый метод `PrintAll<T>(IEnumerable<T>)`;
- `Program.cs` — коллекции (`Duration[]`, `List`, `LinkedList`, `SortedDictionary`, `ReadOnlySpan`), LINQ (`MinBy`/`MaxBy`, `Find`, `Any`, `ToList`, `Where`, `Select`, `Sort`, `RemoveAll`), `switch`, захват переменной и делегаты.

#### Сборка и запуск C# из командной строки
Требуется .NET SDK (версия 9.0 или выше).
```bash
dotnet build csharp
dotnet run --project csharp
```
