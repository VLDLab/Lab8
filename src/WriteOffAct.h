#pragma once

#include <string>
#include <iostream>

class WriteOffAct
{
private:
    int inventoryNumber;
    int quantity;
    std::string reason;

public:
    WriteOffAct();

    WriteOffAct(int inventoryNumber,
        int quantity,
        const std::string& reason);

    int getInventoryNumber() const;
    int getQuantity() const;
    const std::string& getReason() const;

    friend std::ostream& operator<<(std::ostream& out,
        const WriteOffAct& act);
};