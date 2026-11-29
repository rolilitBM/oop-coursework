# Курсовая работа / Лабораторная работа № 4: Наследование (C++ и C#)

**Тема курсовой работы:** Проектирование и разработка графического движка 2D-анимации и интерполяции ключевых кадров.  
**Тема ЛР 4:** Наследование, абстрактный базовый класс, конструкторы и копирование, строки, `this`, статические члены.

## Структура проекта

### Часть 1 — C++ (корень репозитория)
Иерархия элементов сцены в пространстве имён `motion` (C++17, только умные указатели):
- `base_element.hpp` / `base_element.cpp` — абстрактный базовый класс `BaseElement` (общие поля, `protected FormatHeader()`, чисто виртуальные `IsReady()` и `Clone()`, виртуальный `Describe()` и `virtual ~BaseElement()`, статический генератор ID);
- `image.hpp` / `image.cpp` — наследник `Image : public BaseElement` (`Describe()` с вызовом базы, глубокое копирование по правилу пяти и `ShallowCopy()` для поверхностной копии);
- `text_element.hpp` / `text_element.cpp` — наследник `TextElement final : public BaseElement` (`Describe()` без вызова базы, `final`);
- `source_file.hpp` / `source_file.cpp` — исходный файл изображения `SourceFile`;
- `project.hpp` / `project.cpp` — проект `Project` с полиморфным хранением `std::vector<std::unique_ptr<BaseElement>>`;
- `main.cpp` — демонстрация полиморфного массива `std::unique_ptr<BaseElement>`, порядка конструкторов/деструкторов, поверхностной и глубокой копии, `Clone()`, `this`, `std::string` и статических членов.

#### Сборка и запуск C++ из командной строки
Через CMake (MSVC / Visual Studio):
```bash
cmake -S . -B build -G Ninja
cmake --build build
./build/oop_coursework.exe
```
Или напрямую через `g++`:
```bash
g++ main.cpp base_element.cpp image.cpp text_element.cpp project.cpp source_file.cpp -std=c++17 -o oop_coursework
./oop_coursework
```

### Часть 2 — C# (`csharp/`)
Та же иерархия (`BaseElement`, `Image`, `sealed TextElement`, `Project`, `SourceFile`, `CanvasPoint`) на C# (.NET 9):
- `abstract class BaseElement`, `: base(...)`, `protected FormatHeader()`, `override` с `base.Describe()` и без него, `sealed`;
- поверхностная копия (`MemberwiseClone()`) и глубокая копия (конструктор копирования);
- `Equals` и `GetHashCode`, `this`, статические члены, `using static System.Math;` и псевдоним типа `using ElementList = ...;`.

#### Сборка и запуск C# из командной строки
Требуется .NET SDK (версия 9.0 или выше).
```bash
dotnet build csharp
dotnet run --project csharp
```
