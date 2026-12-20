#pragma once
#include <compare>
#include <iomanip>
#include <iostream>

class Money
{
private:
    long long m_kopecks{ 0 };

public:
    Money() = default;

    explicit Money(long long rubles, int kopecks = 0)
        : m_kopecks{ rubles * 100 + kopecks }
    {}

    [[nodiscard]] long long GetKopecks() const noexcept { return m_kopecks; }

    // Составное присваивание — метод
    Money& operator+=(Money other)
    {
        m_kopecks += other.m_kopecks;
        return *this;
    }

    // Бинарные операторы — свободные дружественные функции
    friend Money operator+(Money left, Money right)
    {
        left += right;
        return left;
    }

    friend Money operator*(Money price, int count)
    {
        price.m_kopecks *= count;
        return price;
    }

    friend Money operator*(int count, Money price)
    {
        return price * count;
    }

    // C++20: автоматически создаёт ==, !=, <, <=, >, >=
    auto operator<=>(const Money&) const = default;

    // Дружественный оператор вывода в поток
    friend std::ostream& operator<<(std::ostream& out, Money money)
    {
        out << money.m_kopecks / 100 << ","
            << std::setw(2) << std::setfill('0') << money.m_kopecks % 100
            << std::setfill(' ') << " руб.";
        return out;
    }
};
