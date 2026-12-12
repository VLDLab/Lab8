#include <iostream>
#include <vector>

#include "SportItem.h"
#include "WriteOffAct.h"
#include "Algorithms.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::vector<SportItem> items;

    items.emplace_back(101, "Футбольний м'яч", "Добрий", 10);
    items.emplace_back(102, "Тенісна ракетка", "Зношений", 3);
    items.emplace_back(103, "Баскетбольний м'яч", "Добрий", 7);
    items.emplace_back(104, "Скакалка", "Зношений", 2);

    std::vector<WriteOffAct> acts;

    acts.emplace_back(102, 1, "Пошкодження ручки");

    std::cout << "=== Спортивний інвентар ===\n";

    for (const auto& item : items)
    {
        std::cout << item << '\n';
    }

    std::cout << "\n=== Акти списання ===\n";

    for (const auto& act : acts)
    {
        std::cout << act << '\n';
    }

    auto found = findIf(items, [](const SportItem& item)
        {
            return item.getInventoryNumber() == 102;
        });

    std::cout << "\n=== Результат пошуку ===\n";

    if (found != items.end())
    {
        std::cout << *found << '\n';
    }
    else
    {
        std::cout << "Предмет не знайдено\n";
    }

    auto wornCount = countIf(items, [](const SportItem& item)
        {
            return item.getCondition() == "Зношений";
        });

    std::cout << "\n=== Статистика ===\n";
    std::cout << "Кількість позицій зі зношеним інвентарем: "
        << wornCount << '\n';

    return 0;
}