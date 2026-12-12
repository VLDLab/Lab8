#pragma once

#include <vector>
#include <cstddef>

template <typename T>
class Catalog
{
private:
    std::vector<T> data_;

public:
    void add(const T& item)
    {
        data_.push_back(item);
    }

    std::size_t size() const
    {
        return data_.size();
    }

    bool empty() const
    {
        return data_.empty();
    }

    T& at(std::size_t index)
    {
        return data_.at(index);
    }

    const T& at(std::size_t index) const
    {
        return data_.at(index);
    }

    auto begin()
    {
        return data_.begin();
    }

    auto end()
    {
        return data_.end();
    }

    auto begin() const
    {
        return data_.begin();
    }

    auto end() const
    {
        return data_.end();
    }
};