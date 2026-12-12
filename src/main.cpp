#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>
#include <algorithm>

#include "SportItem.h"
#include "WriteOffAct.h"
#include "Algorithms.h"
#include "Catalog.h"
#include "Inventory.h"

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

    try
    {
        writeOff(items, acts,
            { 102, 1, "Пошкодження ручки" });

        std::cout << "\nСписання виконано успішно!\n";
    }
    catch (const std::invalid_argument& error)
    {
        std::cout << "Помилка: "
            << error.what() << '\n';
    }

    std::cout << "\n=== Спортивний інвентар ===\n";

    printAll(items);

    std::cout << "\n=== Акти списання ===\n";

    printAll(acts);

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

    std::cout << "\n=== Сортування елементів ===\n";

    Catalog<int> values;

    values.add(5);
    values.add(1);
    values.add(4);

    std::sort(values.begin(), values.end());

    for (int value : values)
    {
        std::cout << value << " ";
    }

    std::cout << '\n';

    std::cout << "\n=== Шаблонні функції для чисел ===\n";

    printAll(values);

    auto even = [](int value)
        {
            return value % 2 == 0;
        };

    auto firstEven = findIf(values, even);

    if (firstEven != values.end())
    {
        std::cout << "Перше парне число: "
            << *firstEven << '\n';  
    }

    std::cout << "Кількість парних чисел: "
        << countIf(values, even) << '\n';

    std::cout << "Перевірка через count_if: "
        << std::count_if(values.begin(), values.end(), even)
        << '\n';

    auto squares = transformTo(values, [](int value)
        {
            return value * value;
        });

    std::cout << "\nКвадрати чисел:\n";

    printAll(squares);

    auto sum = reduce(values, 0, [](int total, int value)
        {
            return total + value;
        });

    std::cout << "Сума чисел: " << sum << '\n';

    std::cout << "\n=== Назви спортивного інвентарю ===\n";

    auto itemNames = transformTo(items, [](const SportItem& item)
        {
            return item.getName();
        });

    printAll(itemNames);

    auto totalQuantity = reduce(items, 0,
        [](int total, const SportItem& item)
        {
            return total + item.getQuantity();
        });

    std::cout << "\nЗагальна кількість інвентарю: "
        << totalQuantity << '\n';

    std::cout << "\n=== Перевірка спеціалізації bool ===\n";

    std::cout << "Чи є предмет зношеним:\n";

    auto wornFlags = transformTo(items,
        [](const SportItem& item)
        {
            return item.getCondition() == "Зношений";
        });

    printAll(wornFlags);

    return 0;
}