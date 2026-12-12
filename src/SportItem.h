#pragma once

#include <string>
#include <iostream>

class SportItem
{
private:
    int inventoryNumber;
    std::string name;
    std::string condition;
    int quantity;

public:
    SportItem();

    SportItem(int inventoryNumber,
        const std::string& name,
        const std::string& condition,
        int quantity);

    int getInventoryNumber() const;
    const std::string& getName() const;
    const std::string& getCondition() const;
    int getQuantity() const;

    void setCondition(const std::string& condition);
    void setQuantity(int quantity);

    friend std::ostream& operator<<(std::ostream& out,
        const SportItem& item);
};