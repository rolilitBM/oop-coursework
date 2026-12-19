# Курсовая работа / Лабораторная работа № 5: Полиморфизм (C++ и C#)

**Тема курсовой работы:** Проектирование и разработка графического движка 2D-анимации и интерполяции ключевых кадров.  
**Тема ЛР 5:** Интерфейсы, множественное наследование, раннее и позднее связывание, проверка типа во время выполнения, динамическое конфигурирование поведения и исключения.

## Структура проекта

### Часть 1 — C++ (корень репозитория)
Иерархия элементов сцены в пространстве имён `motion` (C++17, без `new`/`delete`, деструкторы и перемещение помечены `noexcept`):
- `i_scalable.hpp` — интерфейс `IScalable` (контракт масштабирования: `Scale`, `GetScale`);
- `i_interpolator.hpp` — интерфейс поведения `IInterpolator` (`Evaluate`, `GetName`);
- `interpolators.hpp` / `interpolators.cpp` — стратегии `LinearInterpolator` и `EaseInOutInterpolator`;
- `exceptions.hpp` — собственные исключения предметной области: `InvalidOpacityError`, `InvalidScaleError`, `ProjectNotReadyError`;
- `base_element.hpp` / `base_element.cpp` — абстрактный базовый класс `BaseElement` (невиртуальный `GetKind()`, виртуальный `Describe()`, проверка прозрачности с выбросом `InvalidOpacityError`);
- `image.hpp` / `image.cpp` — `Image : public BaseElement, public IScalable`;
- `text_element.hpp` / `text_element.cpp` — `TextElement final : public BaseElement, public IScalable`;
- `guide_line.hpp` / `guide_line.cpp` — `GuideLine final : public BaseElement` (направляющая, не реализует `IScalable`);
- `source_file.hpp` / `source_file.cpp` — исходный файл изображения `SourceFile`;
- `project.hpp` / `project.cpp` — проект `Project` с динамическим конфигурированием `std::unique_ptr<IInterpolator>` и выбросом `ProjectNotReadyError` при экспорте неготовой сцены;
- `main.cpp` — демонстрация всех механизмов ЛР 5.

#### Сборка и запуск C++ из командной строки
Через CMake (MSVC / Visual Studio):
```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/oop_coursework.exe
```
Или напрямую через `g++`:
```bash
g++ main.cpp base_element.cpp image.cpp text_element.cpp guide_line.cpp interpolators.cpp project.cpp source_file.cpp -std=c++17 -o oop_coursework
./oop_coursework
```

### Часть 2 — C# (`csharp/`)
Та же архитектура на C# (.NET 9):
- интерфейсы `IScalable` и `IInterpolator`, стратегии `LinearInterpolator` и `EaseInOutInterpolator`, класс `GuideLine`;
- стандартный интерфейс `IComparable<BaseElement>` (сортировка элементов по имени через `Array.Sort`);
- раннее связывание через `new GetKind()` против позднего `override Describe()`;
- проверка типа через `is` и `as`;
- собственные исключения (`InvalidOpacityException`, `InvalidScaleException`, `ProjectNotReadyException`) с перехватом и блоком `finally`.

#### Сборка и запуск C# из командной строки
Требуется .NET SDK (версия 9.0 или выше).
```bash
dotnet build csharp
dotnet run --project csharp
```
