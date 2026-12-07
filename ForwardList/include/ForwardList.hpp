#pragma once

#include <cstddef>
#include <utility>
#include <stdexcept>
#include <initializer_list>

template <typename T>
class ForwardList {
private:
    struct Node {
        T data;
        Node* next;

        template <typename... Args>
        explicit Node(Node* nxt, Args&&... args)
            : data(std::forward<Args>(args)...),
              next(nxt) {}
    };

    Node* head = nullptr;
    std::size_t size_ = 0;

  
    Node* node_at(std::size_t index) const 
    {
        if (index >= size_) 
        {
            throw std::out_of_range("Index out of range");
        }
        Node* current = head;
        while (index--) 
        {
            current = current->next;
        }
        return current;
    }

    template <typename U>
    void insert_impl(std::size_t index, U&& value) 
    {
        if (index > size_) 
        {
            throw std::out_of_range("Index out of range");
        }
        if (index == 0) 
        {
            emplace_front(std::forward<U>(value));
            return;
        }
        Node* prev = node_at(index - 1);
        Node* new_node = new Node(prev->next, std::forward<U>(value));
        prev->next = new_node;
        ++size_;
    }

    static void free_chain(Node* current) noexcept 
    {
        while (current != nullptr) 
        {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

public:
    ForwardList() = default;

    ForwardList(std::initializer_list<T> init) 
    {
        try 
        {
            Node** link = &head;
            for (const auto& value : init) 
            {
                *link = new Node(nullptr, value);
                link = &(*link)->next;
                ++size_;
            }
        } catch (...) 
        {
            clear();
            throw;
        }
    }

    ForwardList(const ForwardList& other) 
    {
        try 
        {
            Node** link = &head;
            for (const Node* c = other.head; c != nullptr; c = c->next) 
            {
                *link = new Node(nullptr, c->data);
                link = &(*link)->next;
                ++size_;
            }
        } catch (...) 
        {
            clear();
            throw;
        }
    }

    ForwardList(ForwardList&& other) noexcept
        : head(std::exchange(other.head, nullptr)),
          size_(std::exchange(other.size_, 0)) {}

    ForwardList& operator=(const ForwardList& other) 
    {
        if (this != &other) 
        {
            ForwardList temp(other);
            swap(temp);
        }
        return *this;
    }

    ForwardList& operator=(ForwardList&& other) noexcept 
    {
        if (this != &other) 
        {
            clear();
            head = std::exchange(other.head, nullptr);
            size_ = std::exchange(other.size_, 0);
        }
        return *this;
    }

    ~ForwardList() 
    {
        clear();
    }

    void swap(ForwardList& other) noexcept 
    {
        std::swap(head, other.head);
        std::swap(size_, other.size_);
    }

    void push_front(const T& value) { emplace_front(value); }
    void push_front(T&& value) { emplace_front(std::move(value)); }

    template <typename... Args>
    T& emplace_front(Args&&... args) 
    {
        Node* new_node = new Node(head, std::forward<Args>(args)...);
        head = new_node;
        ++size_;
        return new_node->data;
    }

    void pop_front() {
        if (head == nullptr) 
        {
            throw std::out_of_range("List is empty");
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        --size_;
    }

    T& front() 
    {
        if (head == nullptr) throw std::out_of_range("List is empty");
        return head->data;
    }

    const T& front() const 
    {
        if (head == nullptr) throw std::out_of_range("List is empty");
        return head->data;
    }

    T& operator[](std::size_t index) { return node_at(index)->data; }
    const T& operator[](std::size_t index) const { return node_at(index)->data; }

    bool empty() const noexcept { return size_ == 0; }
    std::size_t size() const noexcept { return size_; }

    void insert(std::size_t index, const T& value) { insert_impl(index, value); }
    void insert(std::size_t index, T&& value) { insert_impl(index, std::move(value)); }

    void erase(std::size_t index) 
    {
        if (index >= size_) 
        {
            throw std::out_of_range("Index out of range");
        }
        if (index == 0) 
        {
            pop_front();
            return;
        }
        Node* prev = node_at(index - 1);
        Node* victim = prev->next;
        prev->next = victim->next;
        delete victim;
        --size_;
    }

    void remove(const T& value) 
    {
        Node* removed = nullptr;
        Node** link = &head;
        try {
            while (*link != nullptr) 
            {
                if ((*link)->data == value) 
                {
                    Node* n = *link;
                    *link = n->next;
                    n->next = removed;
                    removed = n;
                    --size_;
                } else 
                {
                    link = &(*link)->next;
                }
            }
        } catch (...) 
        {
            free_chain(removed);
            throw;
        }
        free_chain(removed);
    }

    void clear() noexcept 
    {
        free_chain(head);
        head = nullptr;
        size_ = 0;
    }

    void reverse() noexcept 
    {
        Node* prev = nullptr;
        Node* current = head;
        while (current != nullptr) 
        {
            Node* next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        head = prev;
    }
};