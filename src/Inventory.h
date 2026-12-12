#pragma once

#include "Algorithms.h"
#include "SportItem.h"
#include "WriteOffAct.h"

#include <stdexcept>

inline void writeOff(
    Catalog<SportItem>& items,
    Catalog<WriteOffAct>& acts,
    const WriteOffAct& act)
{
    auto it = findIf(items, [&act](const SportItem& item)
        {
            return item.getInventoryNumber() ==
                act.getInventoryNumber();
        });

    if (it == items.end())
    {
        throw std::invalid_argument(
            "Предмет не знайдено");
    }

    int quantity = act.getQuantity();

    if (quantity <= 0 || quantity > it->getQuantity())
    {
        throw std::invalid_argument(
            "Некоректна кількість для списання");
    }

    int remaining = it->getQuantity() - quantity;

    acts.add(act);

    it->setQuantity(remaining);
}