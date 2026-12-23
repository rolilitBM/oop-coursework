#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

namespace motion
{
    class InvalidOpacityError : public std::logic_error
    {
    public:
        explicit InvalidOpacityError(double opacity)
            : std::logic_error{ "недопустимая прозрачность: " + std::to_string(opacity) + " (ожидается 0..100)" }
        {}
    };

    class InvalidScaleError : public std::logic_error
    {
    public:
        explicit InvalidScaleError(double factor)
            : std::logic_error{ "недопустимый масштаб: " + std::to_string(factor) + " (ожидается > 0)" }
        {}
    };

    class ProjectNotReadyError : public std::runtime_error
    {
    public:
        explicit ProjectNotReadyError(std::string_view elementName)
            : std::runtime_error{ "элемент не готов к экспорту: " + std::string{ elementName } }
        {}
    };
}
