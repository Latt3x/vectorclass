#pragma once

#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <initializer_list>

// ООП-обгортка над статичним C-масивом фіксованого розміру N.
// Інтерфейс подібний до Vector<T>, але без методів, що змінюють розмір
// (push_back, pop_back, resize, reserve, clear) - розмір масиву незмінний.
template <typename T, std::size_t N>
class StaticArray
{
public:
    StaticArray() = default;

    StaticArray(std::initializer_list<T> list)
    {
        if (list.size() > N)
        {
            throw std::out_of_range("StaticArray: initializer list is larger than N");
        }
        std::copy(list.begin(), list.end(), data_);
    }

    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }

    T& at(size_t index)
    {
        if (index >= N)
        {
            throw std::out_of_range("StaticArray::at: index out of range");
        }
        return data_[index];
    }

    const T& at(size_t index) const
    {
        if (index >= N)
        {
            throw std::out_of_range("StaticArray::at: index out of range");
        }
        return data_[index];
    }

    constexpr size_t size() const { return N; }
    constexpr bool empty() const { return N == 0; }

    void fill(const T& value)
    {
        std::fill(data_, data_ + N, value);
    }

    T& front() { return data_[0]; }
    const T& front() const { return data_[0]; }

    T& back() { return data_[N - 1]; }
    const T& back() const { return data_[N - 1]; }

    T* begin() { return data_; }
    T* end() { return data_ + N; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + N; }

    T* data() { return data_; }
    const T* data() const { return data_; }

private:
    T data_[N]{};
};