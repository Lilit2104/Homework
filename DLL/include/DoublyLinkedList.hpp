#pragma once

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <utility>

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    std::size_t size_ = 0;

public:
    class ConstIterator;

    class Iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator() = default;

        T& operator*() const;
        T* operator->() const;
        Iterator& operator++();
        Iterator operator++(int);
        Iterator& operator--();
        Iterator operator--(int);
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;

    private:
        friend class DoublyLinkedList;
        friend class ConstIterator;
        Iterator(Node* node, const DoublyLinkedList* list);

        Node* node = nullptr;   
        const DoublyLinkedList* list = nullptr;
    };

    class ConstIterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        ConstIterator() = default;
        ConstIterator(const Iterator& other);  

        const T& operator*() const;
        const T* operator->() const;
        ConstIterator& operator++();
        ConstIterator operator++(int);
        ConstIterator& operator--();
        ConstIterator operator--(int);
        bool operator==(const ConstIterator& other) const;
        bool operator!=(const ConstIterator& other) const;

    private:
        friend class DoublyLinkedList;
        ConstIterator(const Node* node, const DoublyLinkedList* list);

        const Node* node = nullptr;
        const DoublyLinkedList* list = nullptr;
    };

    DoublyLinkedList() = default;
    DoublyLinkedList(std::initializer_list<T> init);
    DoublyLinkedList(const DoublyLinkedList& other);
    DoublyLinkedList(DoublyLinkedList&& other) noexcept;
    DoublyLinkedList& operator=(const DoublyLinkedList& other);
    DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept;
    ~DoublyLinkedList();

    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;

    void push_front(const T& value);
    void push_back(const T& value);
    void pop_front();
    void pop_back();

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    Iterator insert(Iterator pos, const T& value);
    Iterator erase(Iterator pos);
    void remove(const T& value);

    bool empty() const noexcept;
    std::size_t size() const noexcept;
    void clear() noexcept;
    void swap(DoublyLinkedList& other) noexcept;
    void reverse() noexcept;
};

template <typename T>
void swap(DoublyLinkedList<T>& lhs, DoublyLinkedList<T>& rhs) noexcept
{
    lhs.swap(rhs);
}

template <typename T>
bool DoublyLinkedList<T>::empty() const noexcept { return size_ == 0; }

template <typename T>
std::size_t DoublyLinkedList<T>::size() const noexcept { return size_; }

template <typename T>
void DoublyLinkedList<T>::clear() noexcept
{
    while (!empty()) 
    {
        pop_front();
    }
}

template <typename T>
void DoublyLinkedList<T>::swap(DoublyLinkedList& other) noexcept
{
    std::swap(head, other.head);
    std::swap(tail, other.tail);
    std::swap(size_, other.size_);
}

template <typename T>
void DoublyLinkedList<T>::reverse() noexcept
{
    Node* current = head;
    while (current) 
    {
        std::swap(current->prev, current->next);
        current = current->prev;
    }
    std::swap(head, tail);
}


template <typename T>
DoublyLinkedList<T>::DoublyLinkedList(std::initializer_list<T> init)
    : DoublyLinkedList()
{
    for (const auto& value : init) 
    {
        push_back(value);
    }
}

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList(const DoublyLinkedList& other)
    : DoublyLinkedList()
{
    for (const auto& value : other) 
    {
        push_back(value);
    }
}

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList(DoublyLinkedList&& other) noexcept
    : head(other.head), tail(other.tail), size_(other.size_)
{
    other.head = nullptr;
    other.tail = nullptr;
    other.size_ = 0;
}

template <typename T>
DoublyLinkedList<T>& DoublyLinkedList<T>::operator=(const DoublyLinkedList& other)
{
    if (this != &other)
     {
        clear();
        for (const auto& value : other)
     {
            push_back(value);
        }
    }
    return *this;
}

template <typename T>
DoublyLinkedList<T>& DoublyLinkedList<T>::operator=(DoublyLinkedList&& other) noexcept
{
    if (this != &other) 
    {
        clear();
        swap(other);
    }
    return *this;
}

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList() { clear(); }

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::begin() { return Iterator(head, this); }

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::end() { return Iterator(nullptr, this); }

template <typename T>
typename DoublyLinkedList<T>::ConstIterator DoublyLinkedList<T>::begin() const { return ConstIterator(head, this); }

template <typename T>
typename DoublyLinkedList<T>::ConstIterator DoublyLinkedList<T>::end() const { return ConstIterator(nullptr, this); }


template <typename T>
DoublyLinkedList<T>::Iterator::Iterator(Node* node, const DoublyLinkedList* list)
    : node(node), list(list) {}

template <typename T>
T& DoublyLinkedList<T>::Iterator::operator*() const
{
    if (!node) throw std::out_of_range("Dereferencing end() iterator");
    return node->data;
}

template <typename T>
T* DoublyLinkedList<T>::Iterator::operator->() const
{
    if (!node) throw std::out_of_range("Dereferencing end() iterator");
    return &(node->data);
}

template <typename T>
typename DoublyLinkedList<T>::Iterator& DoublyLinkedList<T>::Iterator::operator++()
{
    if (!node) throw std::out_of_range("Incrementing end() iterator");
    node = node->next;
    return *this;
}

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::Iterator::operator++(int)
{
    Iterator temp = *this;
    ++(*this);
    return temp;
}

template <typename T>
typename DoublyLinkedList<T>::Iterator& DoublyLinkedList<T>::Iterator::operator--()
{
    Node* previous = node ? node->prev : list->tail;
    if (!previous) throw std::out_of_range("Decrementing begin() iterator");
    node = previous;
    return *this;
}

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::Iterator::operator--(int)
{
    Iterator temp = *this;
    --(*this);
    return temp;
}

template <typename T>
bool DoublyLinkedList<T>::Iterator::operator==(const Iterator& other) const
{
    return node == other.node && list == other.list;
}

template <typename T>
bool DoublyLinkedList<T>::Iterator::operator!=(const Iterator& other) const { return !(*this == other); }


template <typename T>
DoublyLinkedList<T>::ConstIterator::ConstIterator(const Iterator& other)
    : node(other.node), list(other.list) {}

template <typename T>
DoublyLinkedList<T>::ConstIterator::ConstIterator(const Node* node, const DoublyLinkedList* list)
    : node(node), list(list) {}

template <typename T>
const T& DoublyLinkedList<T>::ConstIterator::operator*() const
{
    if (!node) throw std::out_of_range("Dereferencing end() iterator");
    return node->data;
}

template <typename T>
const T* DoublyLinkedList<T>::ConstIterator::operator->() const
{
    if (!node) throw std::out_of_range("Dereferencing end() iterator");
    return &(node->data);
}

template <typename T>
typename DoublyLinkedList<T>::ConstIterator& DoublyLinkedList<T>::ConstIterator::operator++()
{
    if (!node) throw std::out_of_range("Incrementing end() iterator");
    node = node->next;
    return *this;
}

template <typename T>
typename DoublyLinkedList<T>::ConstIterator DoublyLinkedList<T>::ConstIterator::operator++(int)
{
    ConstIterator temp = *this;
    ++(*this);
    return temp;
}

template <typename T>
typename DoublyLinkedList<T>::ConstIterator& DoublyLinkedList<T>::ConstIterator::operator--()
{
    const Node* previous = node ? node->prev : list->tail;
    if (!previous) throw std::out_of_range("Decrementing begin() iterator");
    node = previous;
    return *this;
}

template <typename T>
typename DoublyLinkedList<T>::ConstIterator DoublyLinkedList<T>::ConstIterator::operator--(int)
{
    ConstIterator temp = *this;
    --(*this);
    return temp;
}

template <typename T>
bool DoublyLinkedList<T>::ConstIterator::operator==(const ConstIterator& other) const
{
    return node == other.node && list == other.list;
}

template <typename T>
bool DoublyLinkedList<T>::ConstIterator::operator!=(const ConstIterator& other) const { return !(*this == other); }

template <typename T>
void DoublyLinkedList<T>::push_front(const T& value)
{
    Node* new_node = new Node{value, nullptr, head};
    if (head) head->prev = new_node;
    else tail = new_node;
    head = new_node;
    ++size_;
}

template <typename T>
void DoublyLinkedList<T>::push_back(const T& value)
{
    Node* new_node = new Node{value, tail, nullptr};
    if (tail) tail->next = new_node;
    else head = new_node;
    tail = new_node;
    ++size_;
}

template <typename T>
void DoublyLinkedList<T>::pop_front()
{
    if (empty()) throw std::out_of_range("pop_front() called on empty list");
    Node* old_head = head;
    head = head->next;
    if (head) head->prev = nullptr;
    else tail = nullptr;
    delete old_head;
    --size_;
}

template <typename T>
void DoublyLinkedList<T>::pop_back()
{
    if (empty()) throw std::out_of_range("pop_back() called on empty list");
    Node* old_tail = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete old_tail;
    --size_;
}

template <typename T>
T& DoublyLinkedList<T>::front()
{
    if (empty()) throw std::out_of_range("front() called on empty list");
    return head->data;
}

template <typename T>
const T& DoublyLinkedList<T>::front() const
{
    if (empty()) throw std::out_of_range("front() called on empty list");
    return head->data;
}

template <typename T>
T& DoublyLinkedList<T>::back()
{
    if (empty()) throw std::out_of_range("back() called on empty list");
    return tail->data;
}

template <typename T>
const T& DoublyLinkedList<T>::back() const
{
    if (empty()) throw std::out_of_range("back() called on empty list");
    return tail->data;
}


template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::insert(Iterator pos, const T& value)
{
    if (pos.list != this) throw std::invalid_argument("Iterator does not belong to this list");
    if (pos.node == nullptr) 
    {
        push_back(value);
        return Iterator(tail, this);
    }
    if (pos.node == head) 
    {
        push_front(value);
        return Iterator(head, this);
    }
    Node* new_node = new Node{value, pos.node->prev, pos.node};
    pos.node->prev->next = new_node;
    pos.node->prev = new_node;
    ++size_;
    return Iterator(new_node, this);
}

template <typename T>
typename DoublyLinkedList<T>::Iterator DoublyLinkedList<T>::erase(Iterator pos)
{
    if (pos.list != this) throw std::invalid_argument("Iterator does not belong to this list");
    if (pos.node == nullptr) throw std::out_of_range("Cannot erase end() iterator");

    Node* victim = pos.node;
    Iterator next_iter(victim->next, this);
    if (victim->prev) victim->prev->next = victim->next;
    else head = victim->next;
    if (victim->next) victim->next->prev = victim->prev;
    else tail = victim->prev;
    delete victim;
    --size_;
    return next_iter;
}

template <typename T>
void DoublyLinkedList<T>::remove(const T& value)
{
    const T target = value;   
    for (Iterator it = begin(); it != end(); ) 
    {
        if (*it == target) it = erase(it);
        else ++it;
    }
}