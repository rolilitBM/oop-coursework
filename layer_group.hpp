#pragma once

#include "i_scalable.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace motion
{
    template <typename T>
        requires std::derived_from<T, IScalable>
    class LayerGroup
    {
    private:
        std::string m_name{};
        std::vector<std::unique_ptr<T>> m_items{};

    public:
        explicit LayerGroup(std::string_view name)
            : m_name{ name }
        {}

        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        void Add(std::unique_ptr<T> item)
        {
            if (item)
            {
                m_items.push_back(std::move(item));
            }
        }

        [[nodiscard]] std::size_t Size() const
        {
            return m_items.size();
        }

        T& operator[](std::size_t index)
        {
            return *m_items.at(index);
        }

        const T& operator[](std::size_t index) const
        {
            return *m_items.at(index);
        }

        void ScaleAll(double factor)
        {
            for (auto& item : m_items)
            {
                item->Scale(factor);
            }
        }

        std::vector<std::unique_ptr<T>> ReleaseAll()
        {
            return std::exchange(m_items, {});
        }

        template <typename U>
            requires std::derived_from<U, T>
        void TakeAll(LayerGroup<U>& other)
        {
            for (auto& item : other.ReleaseAll())
            {
                m_items.push_back(std::move(item));
            }
        }
    };
}
