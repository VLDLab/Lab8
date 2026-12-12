#pragma once

#include <cstddef>
#include <iostream>
#include <type_traits>
#include "Catalog.h"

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

template <typename Container>
void printAll(const Container& container,
    std::ostream& out = std::cout)
{
    if constexpr (
        std::is_arithmetic_v<typename Container::value_type>)
    {
        bool first = true;

        for (const auto& item : container)
        {
            if (!first)
            {
                out << ", ";
            }

            out << item;
            first = false;
        }

        out << '\n';
    }
    else
    {
        for (const auto& item : container)
        {
            out << item << '\n';
        }
    }
}

template <>
inline void printAll<Catalog<bool>>(
    const Catalog<bool>& container,
    std::ostream& out)
{
    for (bool value : container)
    {
        out << (value ? "так" : "ні") << '\n';
    }
}

template <typename Container, typename Function>
auto transformTo(const Container& container, Function func)
{
    using ResultType = std::decay_t<
        decltype(func(*container.begin()))>;

    Catalog<ResultType> result;

    for (const auto& item : container)
    {
        result.add(func(item));
    }

    return result;
}

template <typename Container, typename Result, typename Function>
Result reduce(const Container& container,
    Result initial, Function func)
{
    for (const auto& item : container)
    {
        initial = func(initial, item);
    }

    return initial;
}