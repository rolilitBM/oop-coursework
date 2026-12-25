#pragma once

#include <compare>
#include <iomanip>
#include <ostream>

namespace motion
{
    class Duration
    {
    private:
        long long m_milliseconds{ 0 };

    public:
        Duration() = default;

        explicit Duration(long long seconds, int milliseconds = 0)
            : m_milliseconds{ seconds * 1000 + milliseconds }
        {}

        [[nodiscard]] long long GetMilliseconds() const
        {
            return m_milliseconds;
        }

        Duration& operator+=(Duration other)
        {
            m_milliseconds += other.m_milliseconds;
            return *this;
        }

        Duration& operator*=(int factor)
        {
            m_milliseconds *= factor;
            return *this;
        }

        friend Duration operator+(Duration left, Duration right)
        {
            left += right;
            return left;
        }

        friend Duration operator*(Duration d, int factor)
        {
            d *= factor;
            return d;
        }

        friend Duration operator*(int factor, Duration d)
        {
            return d * factor;
        }

        auto operator<=>(const Duration&) const = default;

        friend std::ostream& operator<<(std::ostream& out, Duration d)
        {
            const long long absMs = d.m_milliseconds < 0 ? -d.m_milliseconds : d.m_milliseconds;
            if (d.m_milliseconds < 0)
            {
                out << '-';
            }
            out << (absMs / 1000) << '.'
                << std::setw(3) << std::setfill('0') << (absMs % 1000)
                << std::setfill(' ') << " с";
            return out;
        }
    };
}
