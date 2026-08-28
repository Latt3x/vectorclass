#pragma once

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <algorithm>
#include <initializer_list>

// Шаблонний аналог std::vector.
// T - тип елементів, що зберігаються у векторі.
template <typename T>
class Vector
{
public:
    Vector() : data_(nullptr), size_(0), capacity_(0) {}

    explicit Vector(size_t initial_size)
        : data_(new T[initial_size]{}), size_(initial_size), capacity_(initial_size) {
    }

    Vector(std::initializer_list<T> list)
        : data_(new T[list.size()]), size_(list.size()), capacity_(list.size())
    {
        std::copy(list.begin(), list.end(), data_);
    }

    // Конструктор копіювання
    Vector(const Vector& other)
        : data_(other.capacity_ ? new T[other.capacity_] : nullptr),
        size_(other.size_), capacity_(other.capacity_)
    {
        std::copy(other.data_, other.data_ + other.size_, data_);
    }

    // Конструктор переміщення
    Vector(Vector&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_)
    {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // Оператор копіювального присвоєння
    Vector& operator=(const Vector& other)
    {
        if (this != &other)
        {
            T* new_data = other.capacity_ ? new T[other.capacity_] : nullptr;
            std::copy(other.data_, other.data_ + other.size_, new_data);
            delete[] data_;
            data_ = new_data;
            size_ = other.size_;
            capacity_ = other.capacity_;
        }
        return *this;
    }

    // Оператор переміщувального присвоєння
    Vector& operator=(Vector&& other) noexcept
    {
        if (this != &other)
        {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    ~Vector()
    {
        delete[] data_;
    }

    void push_back(const T& value)
    {
        if (size_ == capacity_)
        {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data_[size_++] = value;
    }

    void push_back(T&& value)
    {
        if (size_ == capacity_)
        {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data_[size_++] = std::move(value);
    }

    void pop_back()
    {
        if (size_ == 0)
        {
            throw std::out_of_range("Vector::pop_back: vector is empty");
        }
        --size_;
    }

    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }

    T& at(size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Vector::at: index out of range");
        }
        return data_[index];
    }

    const T& at(size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range("Vector::at: index out of range");
        }
        return data_[index];
    }

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    void reserve(size_t new_capacity)
    {
        if (new_capacity <= capacity_)
        {
            return;
        }
        T* new_data = new T[new_capacity]{};
        std::copy(data_, data_ + size_, new_data);
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }

    void resize(size_t new_size)
    {
        if (new_size > capacity_)
        {
            reserve(new_size);
        }
        size_ = new_size;
    }

    void clear() { size_ = 0; }

    T& front() { return data_[0]; }
    const T& front() const { return data_[0]; }

    T& back() { return data_[size_ - 1]; }
    const T& back() const { return data_[size_ - 1]; }

    T* begin() { return data_; }
    T* end() { return data_ + size_; }
    const T* begin() const { return data_; }
    const T* end() const { return data_ + size_; }

private:
    T* data_;
    size_t size_;
    size_t capacity_;
};