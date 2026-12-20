#pragma once
#include <iostream>
#include <memory>
#include <string>

class BaseMachine
{
public:
    BaseMachine(const std::string& id, const std::string& location, int inventoryNumber = 0);
    virtual ~BaseMachine() noexcept;

    virtual std::string Describe() const = 0;
    virtual std::unique_ptr<BaseMachine> Clone() const = 0;

    std::string GetCategory() const { return "Базовая машина"; }
    std::string GetId() const { return m_id; }
    int GetInventoryNumber() const { return m_inventoryNumber; }
    static int GetTotalMachines() { return s_totalMachines; }

protected:
    std::string GetHeader() const;
    BaseMachine(const BaseMachine& other) = default;

    std::string m_id;
    std::string m_location;
    int m_inventoryNumber{ 0 };

private:
    inline static int s_totalMachines{ 0 };
};

// Статический выбор оператора + динамический вызов Describe() внутри
inline std::ostream& operator<<(std::ostream& out, const BaseMachine& machine)
{
    return out << machine.Describe();
}
