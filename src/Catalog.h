#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>
#include <type_traits>

template <typename T>
class Catalog
{
    static_assert(
        std::is_copy_constructible_v<T> ||
        std::is_move_constructible_v<T>,
        "Catalog<T>: T має бути копійовним або переміщуваним"
        );

private:
    T* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void grow()
    {
        std::size_t next = capacity_ == 0 ? 4 : capacity_ * 2;

        auto tmp = std::make_unique<T[]>(next);

        for (std::size_t i = 0; i < size_; ++i)
        {
            tmp[i] = std::move_if_noexcept(data_[i]);
        }

        delete[] data_;

        data_ = tmp.release();
        capacity_ = next;
    }

    void swap(Catalog& other) noexcept
    {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

public:
    using value_type = T;
    using iterator = T*;
    using const_iterator = const T*;

    Catalog() = default;

    ~Catalog()
    {
        delete[] data_;
    }

    Catalog(const Catalog& other)
    {
        Catalog tmp;

        for (const auto& item : other)
        {
            tmp.add(item);
        }

        swap(tmp);
    }

    Catalog& operator=(const Catalog& other)
    {
        Catalog tmp(other);

        swap(tmp);

        return *this;
    }

    Catalog(Catalog&& other) noexcept
    {
        swap(other);
    }

    Catalog& operator=(Catalog&& other) noexcept
    {
        Catalog tmp(std::move(other));

        swap(tmp);

        return *this;
    }

    void add(T item)
    {
        if (size_ == capacity_)
        {
            grow();
        }

        data_[size_] = std::move_if_noexcept(item);
        ++size_;
    }

    std::size_t size() const
    {
        return size_;
    }

    std::size_t capacity() const
    {
        return capacity_;
    }

    bool empty() const
    {
        return size_ == 0;
    }

    T& at(std::size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range(
                "Індекс за межами контейнера");
        }

        return data_[index];
    }

    const T& at(std::size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range(
                "Індекс за межами контейнера");
        }

        return data_[index];
    }

    iterator begin()
    {
        return data_;
    }

    iterator end()
    {
        return size_ ? data_ + size_ : data_;
    }

    const_iterator begin() const
    {
        return data_;
    }

    const_iterator end() const
    {
        return size_ ? data_ + size_ : data_;
    }
};