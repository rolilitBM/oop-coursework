#include "guide_line.hpp"

#include <iostream>

namespace motion
{
    GuideLine::GuideLine(std::string_view name, bool horizontal, double position)
        : BaseElement{ name, horizontal ? 0.0 : position, horizontal ? position : 0.0 }
        , m_horizontal{ horizontal }
    {
        std::cout << "  [GuideLine] создана: " << GetName() << "\n";
    }

    GuideLine::~GuideLine() noexcept
    {
        std::cout << "  [GuideLine] УНИЧТОЖЕНА: " << GetName() << "\n";
    }

    std::string GuideLine::GetKind() const
    {
        return "направляющая";
    }

    bool GuideLine::IsReady() const
    {
        return true;
    }

    std::string GuideLine::Describe() const
    {
        return "Направляющая " + FormatHeader() + (m_horizontal ? " [горизонтальная]" : " [вертикальная]");
    }

    std::unique_ptr<BaseElement> GuideLine::Clone() const
    {
        return std::make_unique<GuideLine>(*this);
    }
}
