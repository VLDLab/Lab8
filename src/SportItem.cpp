#include "SportItem.h"

#include <stdexcept>

SportItem::SportItem()
    : inventoryNumber(0),
    name(""),
    condition(""),
    quantity(0)
{
}

SportItem::SportItem(int inventoryNumber,
    const std::string& name,
    const std::string& condition,
    int quantity)
    : inventoryNumber(inventoryNumber),
    name(name),
    condition(condition),
    quantity(quantity)
{
    if (quantity < 0)
    {
        throw std::invalid_argument("Кількість не може бути від'ємною");
    }
}

int SportItem::getInventoryNumber() const
{
    return inventoryNumber;
}

const std::string& SportItem::getName() const
{
    return name;
}

const std::string& SportItem::getCondition() const
{
    return condition;
}

int SportItem::getQuantity() const
{
    return quantity;
}

void SportItem::setCondition(const std::string& condition)
{
    this->condition = condition;
}

void SportItem::setQuantity(int quantity)
{
    if (quantity < 0)
    {
        throw std::invalid_argument("Кількість не може бути від'ємною");
    }

    this->quantity = quantity;
}

std::ostream& operator<<(std::ostream& out, const SportItem& item)
{
    out << "Інвентарний номер: " << item.inventoryNumber
        << " | Назва: " << item.name
        << " | Стан: " << item.condition
        << " | Кількість: " << item.quantity;

    return out;
}