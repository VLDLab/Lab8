#include <iostream>
#include "SportItem.h"
#include "WriteOffAct.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    SportItem ball(101, "Футбольний м'яч", "Добрий", 10);
    SportItem racket(102, "Тенісна ракетка", "Зношений", 3);

    WriteOffAct act(102, 1, "Пошкодження ручки");

    std::cout << "=== Спортивний інвентар ===\n";
    std::cout << ball << '\n';
    std::cout << racket << '\n';

    std::cout << "\n=== Акти списання ===\n";
    std::cout << act << '\n';

    return 0;
}