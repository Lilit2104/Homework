#pragma once

#include <cstddef>
#include <stdexcept>
#include "ForwardList.hpp"

template <typename T>
class Queue {
public:
    void push(const T& value);
    void pop();

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    bool empty() const;
    std::size_t size() const;
    void swap(Queue<T>& other);

private:
    ForwardList<T> data;
};

template <typename T>
bool Queue<T>::empty() const
{
    return data.empty();
}

template <typename T>
std::size_t Queue<T>::size() const
{
    return data.size();
}

template <typename T>
void Queue<T>::push(const T& value)
{
    data.insert(data.size(), value);
}

template <typename T>
void Queue<T>::pop()
{
    if (data.empty())
    {
        throw std::out_of_range("Queue is empty");
    }
    data.pop_front();
}

template <typename T>
T& Queue<T>::front()
{
    if (data.empty())
    {
        throw std::out_of_range("Queue is empty");
    }
    return data.front();
}

template <typename T>
const T& Queue<T>::front() const
{
    if (data.empty())
    {
        throw std::out_of_range("Queue is empty");
    }
    return data.front();
}

template <typename T>
T& Queue<T>::back()
{
    if (data.empty())
    {
        throw std::out_of_range("Queue is empty");
    }
    return data[data.size() - 1];
}

template <typename T>
const T& Queue<T>::back() const
{
    if (data.empty())
    {
        throw std::out_of_range("Queue is empty");
    }
    return data[data.size() - 1];
}

template <typename T>
void Queue<T>::swap(Queue<T>& other)
{
    data.swap(other.data);
}