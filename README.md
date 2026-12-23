# Курсовая работа / Лабораторная работа № 6: Статический полиморфизм (C++20 и C#)

**Тема курсовой работы:** Проектирование и разработка графического движка 2D-анимации и интерполяции ключевых кадров.  
**Тема ЛР 6:** Перегрузка методов и операторов, дружественные функции, шаблонные функции и классы, концепты C++20 и обобщения C#.

## Структура проекта

### Часть 1 — C++20 (корень репозитория)
Пространство имён `motion` (стандарт **C++20**, без `new`/`delete`, шаблоны и концепты целиком в заголовочных файлах):
- `duration.hpp` — значимый класс `Duration` (длительность/таймкод в миллисекундах) с операторами `+=`, `*=`, `operator<=>`, `friend operator+`, `friend operator*` (в обе стороны) и `friend operator<<`;
- `math_utils.hpp` — концепт `Numeric` (`std::integral || std::floating_point`) и шаблонная функция `Lerp<T>(T from, T to, double t)`;
- `layer_group.hpp` — шаблонный класс `LayerGroup<T>` с концептом `std::derived_from<T, IScalable>`, нешаблонными методами (`Add`, `Size`, `operator[]`, `ScaleAll`, `ReleaseAll`) и шаблонным методом `TakeAll<U>`;
- `base_element.hpp` / `base_element.cpp` — свободный `operator<<` для иерархии (вызывает виртуальный `Describe()`);
- `text_element.hpp` / `text_element.cpp` — `operator==` по содержимому (в C++20 `!=` выводится автоматически);
- `project.hpp` / `project.cpp` — перегруженные методы поиска `FindElement(std::string_view name)` и `FindElement(int id)`;
- `image.hpp` / `image.cpp`, `guide_line.hpp` / `guide_line.cpp`, `i_scalable.hpp`, `i_interpolator.hpp`, `interpolators.hpp` / `.cpp`, `exceptions.hpp`, `source_file.hpp` / `.cpp` — классы иерархии и поведения из ЛР 4–5;
- `main.cpp` — демонстрация всех механизмов ЛР 6.

#### Сборка и запуск C++20 из командной строки
Через CMake (MSVC / Visual Studio, флаг `/std:c++20` задаётся через `CMAKE_CXX_STANDARD 20`):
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
Та же функциональность на C# (.NET 9):
- `Duration.cs` — `readonly struct Duration` с операторами `+`, `*`, `==`, `!=`, `<`, `>`, `Equals`, `GetHashCode`, `CompareTo`, `ToString()` и `internal`-свойством `Milliseconds`;
- `MathUtils.cs` — обобщённый метод `Lerp<T>(T from, T to, double t) where T : INumber<T>`;
- `LayerGroup.cs` — обобщённый класс `LayerGroup<T> where T : IScalable` с индексатором `this[int]` и обобщённым методом `TakeAll<U>`;
- `Project.cs` — перегруженные методы `FindElement(string name)` и `FindElement(int id)`.

#### Сборка и запуск C# из командной строки
Требуется .NET SDK (версия 9.0 или выше).
```bash
dotnet build csharp
dotnet run --project csharp
```
