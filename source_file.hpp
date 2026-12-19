#pragma once

#include <string>
#include <string_view>

namespace motion
{
    class SourceFile
    {
    private:
        std::string m_path{};
        bool m_available{ false };

    public:
        SourceFile();
        SourceFile(std::string_view path, bool available = true);
        SourceFile(const SourceFile& other);
        SourceFile(SourceFile&& other) noexcept = default;
        SourceFile& operator=(const SourceFile& other);
        SourceFile& operator=(SourceFile&& other) noexcept = default;
        ~SourceFile() noexcept;

        [[nodiscard]] bool IsAvailable() const
        {
            return m_available;
        }

        void UpdatePath(std::string_view newPath);

        [[nodiscard]] std::string_view GetPath() const
        {
            return m_path;
        }

        void MarkMissing();
        void Restore();
        void Describe() const;
    };
}
