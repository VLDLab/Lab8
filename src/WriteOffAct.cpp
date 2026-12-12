#include "WriteOffAct.h"

#include <stdexcept>

WriteOffAct::WriteOffAct()
    : inventoryNumber(0),
    quantity(0),
    reason("")
{
}

WriteOffAct::WriteOffAct(int inventoryNumber,
    int quantity,
    const std::string& reason)
    : inventoryNumber(inventoryNumber),
    quantity(quantity),
    reason(reason)
{
    if (quantity <= 0)
    {
        throw std::invalid_argument(
            "Кількість для списання має бути додатною");
    }
}

int WriteOffAct::getInventoryNumber() const
{
    return inventoryNumber;
}

int WriteOffAct::getQuantity() const
{
    return quantity;
}

const std::string& WriteOffAct::getReason() const
{
    return reason;
}

std::ostream& operator<<(std::ostream& out,
    const WriteOffAct& act)
{
    out << "Інвентарний номер: " << act.inventoryNumber
        << " | Списано: " << act.quantity
        << " | Причина: " << act.reason;

    return out;
}