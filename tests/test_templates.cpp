#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <algorithm>
#include <sstream>
#include <string>
#include <utility>

#include "Catalog.h"
#include "Algorithms.h"
#include "SportItem.h"
#include "WriteOffAct.h"
#include "Inventory.h"

TEST_CASE("Catalog int")
{
    Catalog<int> catalog;

    catalog.add(10);
    catalog.add(20);

    CHECK(catalog.size() == 2);
    CHECK(catalog.at(0) == 10);
    CHECK(catalog.at(1) == 20);
}

TEST_CASE("Catalog string")
{
    Catalog<std::string> catalog;

    catalog.add("Football");
    catalog.add("Racket");

    CHECK(catalog.size() == 2);
    CHECK(catalog.at(0) == "Football");
}

TEST_CASE("Catalog SportItem")
{
    Catalog<SportItem> catalog;

    catalog.add({ 101, "Football", "Good", 10 });

    CHECK(catalog.size() == 1);
    CHECK(catalog.at(0).getQuantity() == 10);
}

TEST_CASE("Capacity growth")
{
    Catalog<int> catalog;

    int expected[] = { 4, 4, 4, 4, 8, 8, 8, 8, 16 };

    for (int i = 0; i < 9; ++i)
    {
        catalog.add(i);

        CHECK(catalog.capacity() ==
            static_cast<std::size_t>(expected[i]));
    }
}

TEST_CASE("Copy constructor")
{
    Catalog<int> original;

    original.add(10);

    Catalog<int> copy = original;

    copy.at(0) = 100;

    CHECK(original.at(0) == 10);
    CHECK(copy.at(0) == 100);
}

TEST_CASE("Move constructor")
{
    Catalog<int> original;

    original.add(50);

    Catalog<int> moved = std::move(original);

    CHECK(original.empty());
    CHECK(moved.size() == 1);
    CHECK(moved.at(0) == 50);
}

TEST_CASE("Range based loop")
{
    Catalog<int> catalog;

    catalog.add(1);
    catalog.add(2);
    catalog.add(3);

    int sum = 0;

    for (int value : catalog)
    {
        sum += value;
    }

    CHECK(sum == 6);
}

TEST_CASE("Find missing element")
{
    Catalog<int> catalog;

    catalog.add(10);

    auto result = findIf(catalog, [](int value)
        {
            return value == 100;
        });

    CHECK(result == catalog.end());
}

TEST_CASE("Reduce empty catalog")
{
    Catalog<int> catalog;

    auto result = reduce(catalog, 5,
        [](int sum, int value)
        {
            return sum + value;
        });

    CHECK(result == 5);
}

TEST_CASE("Bool specialization")
{
    Catalog<bool> catalog;

    catalog.add(true);
    catalog.add(false);

    std::ostringstream output;

    printAll(catalog, output);

    CHECK(output.str() == "так\nні\n");
}

TEST_CASE("Out of range")
{
    Catalog<int> catalog;

    CHECK_THROWS_AS(catalog.at(5), std::out_of_range);
}

TEST_CASE("Sorting")
{
    Catalog<int> catalog;

    catalog.add(5);
    catalog.add(1);
    catalog.add(4);

    std::sort(catalog.begin(), catalog.end());

    CHECK(catalog.at(0) == 1);
    CHECK(catalog.at(1) == 4);
    CHECK(catalog.at(2) == 5);
}

TEST_CASE("Assignment operators")
{
    Catalog<int> original;
    original.add(25);

    Catalog<int> copy;
    copy = original;

    copy.at(0) = 50;

    CHECK(original.at(0) == 25);

    Catalog<int> moved;
    moved = std::move(copy);

    CHECK(copy.empty());
    CHECK(moved.at(0) == 50);
}

TEST_CASE("String algorithms")
{
    Catalog<std::string> names;

    names.add("Ball");
    names.add("Racket");

    auto predicate = [](const std::string& name)
        {
            return name.size() > 4;
        };

    auto found = findIf(names, predicate);

    REQUIRE(found != names.end());
    CHECK(*found == "Racket");

    CHECK(countIf(names, predicate) == 1);

    auto lengths = transformTo(names,
        [](const std::string& name)
        {
            return name.size();
        });

    CHECK(lengths.at(0) == 4);
    CHECK(lengths.at(1) == 6);

    auto total = reduce(names, std::size_t{ 0 },
        [](std::size_t sum, const std::string& name)
        {
            return sum + name.size();
        });

    CHECK(total == 10);

    std::ostringstream output;

    printAll(names, output);

    CHECK(output.str() == "Ball\nRacket\n");
}

TEST_CASE("Successful write off")
{
    Catalog<SportItem> items;
    Catalog<WriteOffAct> acts;

    items.add({ 101, "Football", "Good", 10 });

    writeOff(items, acts, { 101, 3, "Damage" });

    CHECK(items.at(0).getQuantity() == 7);
    CHECK(acts.size() == 1);
    CHECK(acts.at(0).getQuantity() == 3);
}

TEST_CASE("Invalid write off")
{
    Catalog<SportItem> items;
    Catalog<WriteOffAct> acts;

    items.add({ 101, "Football", "Good", 5 });

    WriteOffAct act(101, 10, "Damage");

    CHECK_THROWS_AS(
        writeOff(items, acts, act),
        std::invalid_argument);

    CHECK(items.at(0).getQuantity() == 5);
    CHECK(acts.empty());
}