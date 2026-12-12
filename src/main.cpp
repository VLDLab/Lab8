#include <iostream>
#include "SportItem.h"

int main()
{
    SportItem ball(101, "Football", "Good", 10);
    SportItem racket(102, "Tennis racket", "Worn", 3);

    std::cout << ball << '\n';
    std::cout << racket << '\n';

    return 0;
}