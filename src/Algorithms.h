#pragma once

#include <cstddef>

template <typename Container, typename Predicate>
auto findIf(Container& container, Predicate predicate)
{
    for (auto it = container.begin(); it != container.end(); ++it)
    {
        if (predicate(*it))
        {
            return it;
        }
    }

    return container.end();
}

template <typename Container, typename Predicate>
std::size_t countIf(const Container& container, Predicate predicate)
{
    std::size_t count = 0;

    for (const auto& item : container)
    {
        if (predicate(item))
        {
            ++count;
        }
    }

    return count;
}