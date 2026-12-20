#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>
#include <windows.h>

#include "BaseMachine.hpp"
#include "CoffeeMachine.hpp"
#include "DiscountPolicy.hpp"
#include "IPreparable.hpp"
#include "Money.hpp"
#include "SnackMachine.hpp"
#include "TeaMachine.hpp"
#include "Catalog.hpp"

using Network = std::vector<std::unique_ptr<BaseMachine>>;

// 1. Перегрузка функций: поиск по id (строка) и по инвентарному номеру (число)
const BaseMachine* Find(const Network& network, std::string_view id)
{
    for (const auto& machine : network)
    {
        if (machine->GetId() == id)
        {
            return machine.get();
        }
    }
    return nullptr;
}

const BaseMachine* Find(const Network& network, int inventoryNumber)
{
    for (const auto& machine : network)
    {
        if (machine->GetInventoryNumber() == inventoryNumber)
        {
            return machine.get();
        }
    }
    return nullptr;
}

// 5. Шаблонная функция с концептом Numeric
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole == 0)
    {
        throw std::invalid_argument{ "Percent: whole == 0" };
    }
    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    std::cout << std::boolalpha;

    std::cout << "=== 1. Перегрузка функций Find ===\n";
    Network network;
    network.push_back(std::make_unique<CoffeeMachine>("CM-01", "Холл", "Arabica", std::make_shared<Recipe>("Cappuccino", 10, 5)));
    network.push_back(std::make_unique<TeaMachine>("TM-01", "2 этаж"));
    network.push_back(std::make_unique<SnackMachine>("SM-01", "1 этаж", 20));

    const BaseMachine* byId = Find(network, "TM-01");
    const BaseMachine* byInv = Find(network, 0);
    if (byId) std::cout << "Найдено по id: " << byId->GetId() << "\n";
    if (byInv) std::cout << "Найдено по инв. номеру 0: " << byInv->GetId() << "\n";

    std::cout << "\n=== 2. Класс Money и перегрузка операторов ===\n";
    const Money fine{ 10 };          // 10 руб. в день
    const Money deposit{ 250, 50 };  // залог 250 руб. 50 коп.

    Money total = fine * 12 + deposit;
    total += Money{ 0, 99 };
    std::cout << "Итого штраф+залог: " << total << "\n";
    std::cout << "fine < deposit: " << (fine < deposit) << "\n";
    std::cout << "fine == Money{10, 0}: " << (fine == Money{ 10, 0 }) << "\n";

    std::cout << "\n=== 3. Сравнение объектов иерархии ===";
    CoffeeMachine cm1("CM-01", "Холл", "Arabica", nullptr);
    CoffeeMachine cm2("CM-01", "Другой холл", "Robusta", nullptr);
    std::cout << "\ncm1 == cm2 (по id): " << (cm1 == cm2) << "\n";

    std::cout << "\n=== 4. Вывод иерархии через operator<< ===\n";
    for (const auto& machine : network)
    {
        std::cout << *machine << "\n"; // статический оператор + виртуальный Describe()
    }

    std::cout << "\n=== 5. Шаблонная функция Percent ===";
    std::cout << "\nPercent(3, 12) = " << Percent(3, 12) << "%\n";
    std::cout << "Percent(1.5, 6.0) = " << Percent(1.5, 6.0) << "%\n";

    std::cout << "\n=== 6. Шаблонный класс Catalog ===\n";
    Catalog<CoffeeMachine> coffeeCatalog{ "Кофейные автоматы" };
    coffeeCatalog.Add(std::make_unique<CoffeeMachine>("CM-02", "Буфет"));
    coffeeCatalog.Add(std::make_unique<CoffeeMachine>("CM-03", "Вестибюль"));

    std::cout << "В каталоге кофемашин: " << coffeeCatalog.Size()
              << ", доступно: " << coffeeCatalog.CountAvailable() << "\n";
    std::cout << "Описание coffeeCatalog[0]: " << coffeeCatalog[0].Describe() << "\n";

    Catalog<IPreparable> forLending{ "Готовые к выдаче" };
    forLending.Add(std::make_unique<TeaMachine>("TM-02", "3 этаж"));
    forLending.TakeAll(coffeeCatalog); // U = CoffeeMachine : derived_from<U, IPreparable>

    std::cout << "После TakeAll: forLending = " << forLending.Size()
              << ", coffeeCatalog = " << coffeeCatalog.Size() << "\n";

    // Демонстрация работы через интерфейс (ЛР5)
    for (std::size_t i = 0; i < forLending.Size(); ++i)
    {
        try
        {
            forLending[i].PrepareDrink("Latte");
        }
        catch (const NoIngredientsException& e)
        {
            std::cout << "[Исключение] " << e.what() << "\n";
        }
    }

    return 0;
}
