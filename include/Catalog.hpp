#pragma once
#include <concepts>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "IPreparable.hpp"

template <typename T>
    requires std::derived_from<T, IPreparable>
class Catalog
{
private:
    std::string m_name{};
    std::vector<std::unique_ptr<T>> m_items{};

public:
    explicit Catalog(std::string_view name)
        : m_name{ name }
    {}

    void Add(std::unique_ptr<T> item)
    {
        m_items.push_back(std::move(item));
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_items.size();
    }

    T& operator[](std::size_t index)
    {
        return *m_items.at(index);
    }

    [[nodiscard]] std::size_t CountAvailable() const
    {
        std::size_t count = 0;
        for (const auto& item : m_items)
        {
            if (item->IsReady())
            {
                ++count;
            }
        }
        return count;
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_items, {});
    }

    // Шаблонный метод со своим параметром U
    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(Catalog<U>& other)
    {
        for (auto& item : other.ReleaseAll())
        {
            m_items.push_back(std::move(item));
        }
    }
};
