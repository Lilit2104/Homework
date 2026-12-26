#pragma once

#include <cstddef>
#include "ForwardList.hpp"

template <typename T>
class Stack {
public:
    void push(const T& value);  
    void pop();                 

    T& top();
    const T& top() const;

    bool empty() const;
    std::size_t size() const;
    void swap(Stack<T>& other);

private:
    ForwardList<T> data;
};


template <typename T>
bool Stack<T>::empty() const
{
    return data.empty();
}

template <typename T>
std::size_t Stack<T>::size() const
{
    return data.size();
}

template <typename T>
void Stack<T>::push(const T& value)
{
    data.push_front(value);
}

template <typename T>
void Stack<T>::pop()
{
    if (empty()) 
    {
        throw std::out_of_range("Stack is empty");
    }
    data.pop_front();
}

template <typename T>
T& Stack<T>::top()
{
    if (empty()) 
    {
        throw std::out_of_range("Stack is empty");
    }
    return data.front();
}

template <typename T>
const T& Stack<T>::top() const
{
    if (empty()) 
    {
        throw std::out_of_range("Stack is empty");
    }
    return data.front();
}

template <typename T>
void Stack<T>::swap(Stack<T>& other)
{
    data.swap(other.data);
}

