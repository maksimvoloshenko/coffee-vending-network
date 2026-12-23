#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <numeric>
#include <ranges>
#include <span>
#include <string>
#include <variant>
#include <vector>
#include <windows.h>

#include "BaseMachine.hpp"
#include "CoffeeMachine.hpp"
#include "IPreparable.hpp"
#include "Money.hpp"
#include "Recipe.hpp"
#include "SnackMachine.hpp"
#include "TeaMachine.hpp"

struct OrderRecord
{
    std::string customer{};
    std::string machineId{};
    int overdueDays{ 0 };
    bool completed{ false };
};

struct Cash
{
    Money amount{};
};

struct Card
{
    Money amount{};
    std::string lastDigits{};
};

struct Waiver
{
    std::string reason{};
};

using Payment = std::variant<Cash, Card, Waiver>;

template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

template <typename... Handlers>
Overloaded(Handlers...) -> Overloaded<Handlers...>;

class OrderRegistry
{
private:
    int m_graceDays{ 3 };
    std::vector<OrderRecord> m_orders;

public:
    void Add(OrderRecord order)
    {
        m_orders.push_back(std::move(order));
    }

    [[nodiscard]] int CountDebtors() const
    {
        return static_cast<int>(std::ranges::count_if(
            m_orders, [this](const OrderRecord& order) {
                return order.overdueDays > m_graceDays && !order.completed;
            }));
    }
};

class FineCalculator
{
private:
    std::function<Money(const OrderRecord&)> m_rule;

public:
    explicit FineCalculator(std::function<Money(const OrderRecord&)> rule)
        : m_rule(std::move(rule))
    {}

    void SetRule(std::function<Money(const OrderRecord&)> rule)
    {
        m_rule = std::move(rule);
    }

    [[nodiscard]] Money Calculate(const OrderRecord& order) const
    {
        return m_rule(order);
    }
};

Money TotalMoney(std::span<const Money> amounts)
{
    return std::accumulate(amounts.begin(), amounts.end(), Money{});
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    std::cout << std::boolalpha;

    std::cout << "=== 1. Контейнеры ===\n";

    const std::array<Money, 3> DRINK_PRICES{
        Money{ 100 }, Money{ 150 }, Money{ 200 }
    };

    std::vector<std::unique_ptr<BaseMachine>> network;
    network.push_back(std::make_unique<CoffeeMachine>(
        "CM-01", "Холл", "Arabica",
        std::make_shared<Recipe>("Cappuccino", 10, 5)));
    network.push_back(std::make_unique<TeaMachine>("TM-01", "2 этаж"));
    network.push_back(std::make_unique<SnackMachine>("SM-01", "1 этаж", 20));

    std::list<std::string> refillQueue{ "CM-01", "TM-01", "SM-01" };

    std::map<std::string, Money> debts{
        { "Петров", Money{ 120 } },
        { "Иванов", Money{ 30 } }
    };
    debts["Сидоров"] += Money{ 15 };

    std::cout << "Цена среднего напитка: " << DRINK_PRICES[1] << "\n";
    std::cout << "Сумма всех цен: " << TotalMoney(DRINK_PRICES) << "\n";
    std::cout << "Сумма первых двух цен: "
              << TotalMoney(std::span{ DRINK_PRICES }.first(2)) << "\n";

    std::cout << "Долги:\n";
    for (const auto& [reader, debt] : debts)
    {
        std::cout << "  " << reader << ": " << debt << "\n";
    }

    std::cout << "Очередь дозаправки до удаления: " << refillQueue.size() << "\n";
    auto queueIt = std::ranges::find(refillQueue, "TM-01");
    if (queueIt != refillQueue.end())
    {
        refillQueue.erase(queueIt);
    }
    std::cout << "Очередь дозаправки после удаления TM-01: " << refillQueue.size() << "\n";

    std::cout << "\n=== 2. Алгоритмы ===\n";

    std::ranges::sort(network, [](const auto& left, const auto& right) {
        return left->GetId() < right->GetId();
    });

    auto teaIt = std::ranges::find_if(network, [](const auto& machine) {
        return machine->GetId() == "TM-01";
    });
    if (teaIt != network.end())
    {
        std::cout << "Найден автомат: " << **teaIt << "\n";
    }

    std::vector<OrderRecord> orders{
        { "Иванов", "CM-01", 0, true },
        { "Петров", "CM-01", 12, false },
        { "Сидорова", "TM-01", 40, false },
        { "Козлов", "SM-01", 2, false }
    };

    auto maxOverdue = std::ranges::max_element(orders, {}, &OrderRecord::overdueDays);
    auto minOverdue = std::ranges::min_element(orders, {}, &OrderRecord::overdueDays);
    std::cout << "Макс. просрочка: " << maxOverdue->customer
              << " (" << maxOverdue->overdueDays << " дн.)\n";
    std::cout << "Мин. просрочка: " << minOverdue->customer
              << " (" << minOverdue->overdueDays << " дн.)\n";

    std::vector<OrderRecord> overdueOrders;
    std::ranges::copy_if(
        orders,
        std::back_inserter(overdueOrders),
        [](const OrderRecord& order) {
            return order.overdueDays > 0 && !order.completed;
        });
    std::cout << "Просроченных заказов: " << overdueOrders.size() << "\n";

    std::vector<Money> fines;
    std::ranges::transform(
        orders,
        std::back_inserter(fines),
        [](const OrderRecord& order) {
            return Money{ 10 } * order.overdueDays;
        });
    std::cout << "Общая сумма штрафов: " << TotalMoney(fines) << "\n";

    const bool hasBigDebtor = std::ranges::any_of(
        orders, [](const OrderRecord& order) {
            return order.overdueDays > 30;
        });
    std::cout << "Есть должник > 30 дней: " << hasBigDebtor << "\n";

    std::erase_if(orders, [](const OrderRecord& order) {
        return order.completed;
    });
    std::cout << "Заказов после удаления завершённых: " << orders.size() << "\n";

    auto debtorNames = orders
        | std::views::filter([](const OrderRecord& order) {
              return order.overdueDays > 10 && !order.completed;
          })
        | std::views::transform([](const OrderRecord& order) {
              return order.customer;
          });

    std::cout << "Должники (>10 дней): ";
    for (const auto& name : debtorNames)
    {
        std::cout << name << " ";
    }
    std::cout << "\n";

    std::cout << "\n=== 3. std::variant (оплата) ===\n";
    std::vector<Payment> payments{
        Cash{ Money{ 120 } },
        Card{ Money{ 400 }, "4421" },
        Waiver{ "сотрудник" }
    };

    for (const Payment& payment : payments)
    {
        std::visit(Overloaded{
            [](const Cash& cash) {
                std::cout << "наличными " << cash.amount << "\n";
            },
            [](const Card& card) {
                std::cout << "картой *" << card.lastDigits << " " << card.amount << "\n";
            },
            [](const Waiver& waiver) {
                std::cout << "списан: " << waiver.reason << "\n";
            },
        }, payment);
    }

    std::cout << "\n=== 4. Захват переменных ===\n";
    int limit = 10;

    auto byValue = [limit](const OrderRecord& order) {
        return order.overdueDays > limit;
    };
    auto byReference = [&limit](const OrderRecord& order) {
        return order.overdueDays > limit;
    };

    limit = 30;

    std::cout << "count_if byValue (limit был 10): "
              << std::ranges::count_if(overdueOrders, byValue) << "\n";
    std::cout << "count_if byReference (limit стал 30): "
              << std::ranges::count_if(overdueOrders, byReference) << "\n";

    OrderRegistry registry;
    registry.Add(OrderRecord{ "Петров", "CM-01", 5, false });
    registry.Add(OrderRecord{ "Сидорова", "TM-01", 15, false });
    registry.Add(OrderRecord{ "Иванов", "SM-01", 1, false });
    std::cout << "Должников по [this] (льгота 3 дня): "
              << registry.CountDebtors() << "\n";

    std::cout << "\n=== 5. std::function в поле ===\n";
    FineCalculator calculator([](const OrderRecord& order) {
        return Money{ 10 } * order.overdueDays;
    });

    const OrderRecord sample{ "Петров", "CM-01", 12, false };
    std::cout << "Обычный штраф за 12 дней: " << calculator.Calculate(sample) << "\n";

    calculator.SetRule([](const OrderRecord& order) {
        const Money raw = Money{ 5 } * order.overdueDays;
        return raw > Money{ 100 } ? Money{ 100 } : raw;
    });
    std::cout << "Студенческий штраф за 12 дней: " << calculator.Calculate(sample) << "\n";

    std::cout << "\n=== 6. Обобщённая лямбда ===\n";
    auto printContainer = [](const auto& container) {
        for (const auto& item : container)
        {
            std::cout << item << " ";
        }
        std::cout << "\n";
    };

    std::vector<std::string> names{ "CM-01", "TM-01", "SM-01" };
    printContainer(names);
    printContainer(DRINK_PRICES);

    return 0;
}