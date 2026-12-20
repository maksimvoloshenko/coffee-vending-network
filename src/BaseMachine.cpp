#include "BaseMachine.hpp"

BaseMachine::BaseMachine(const std::string& id, const std::string& location, int inventoryNumber)
    : m_id(id), m_location(location), m_inventoryNumber(inventoryNumber)
{
    s_totalMachines++;
    std::cout << "BaseMachine() created: " << m_id << "\n";
}

BaseMachine::~BaseMachine() noexcept
{
    std::cout << "~BaseMachine() destroyed: " << m_id << "\n";
}

std::string BaseMachine::GetHeader() const
{
    return "Machine [" + m_id + "] at " + m_location;
}
