#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>

#include "SportItem.h"
#include "WriteOffAct.h"
#include "Algorithms.h"
#include "Catalog.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Catalog<int> numbers;
    Catalog<std::string> names;
    Catalog<SportItem> items;
    Catalog<WriteOffAct> acts;

    numbers.add(10);
    numbers.add(20);

    names.add("Футбольний м'яч");
    names.add("Тенісна ракетка");

    items.add({ 101, "Футбольний м'яч", "Добрий", 10 });
    items.add({ 102, "Тенісна ракетка", "Зношений", 3 });

    std::cout << "=== Перевірка шаблонного контейнера ===\n";

    std::cout << "Кількість чисел: "
        << numbers.size() << '\n';

    std::cout << "Кількість рядків: "
        << names.size() << '\n';

    std::cout << "Кількість предметів: "
        << items.size() << '\n';

    try
    {
        Catalog<int> test;
        test.at(5);
    }
    catch (const std::out_of_range&)
    {
        std::cout << "Помилка: індекс за межами контейнера\n";
    }

    items.add({ 103, "Баскетбольний м'яч", "Добрий", 7 });
    items.add({ 104, "Скакалка", "Зношений", 2 });

    acts.add({ 102, 1, "Пошкодження ручки" });

    std::cout << "\n=== Спортивний інвентар ===\n";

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

    std::cout << "\n=== Зростання місткості ===\n";

    Catalog<int> growth;

    for (int i = 1; i <= 9; ++i)
    {
        growth.add(i);
        std::cout << growth.capacity() << " ";
    }

    std::cout << '\n';

    std::cout << "\n=== Копіювання контейнера ===\n";

    Catalog<int> copy = growth;

    copy.at(0) = 100;

    std::cout << "Перший елемент оригіналу: "
        << growth.at(0) << '\n';

    std::cout << "Перший елемент копії: "
        << copy.at(0) << '\n';

    std::cout << "\n=== Переміщення контейнера ===\n";

    Catalog<int> moved = std::move(copy);

    std::cout << "Розмір нового контейнера: "
        << moved.size() << '\n';

    std::cout << "Розмір початкового контейнера: "
        << copy.size() << '\n';

    std::cout << "Початковий контейнер порожній: "
        << (copy.empty() ? "Так" : "Ні") << '\n';

    return 0;
}