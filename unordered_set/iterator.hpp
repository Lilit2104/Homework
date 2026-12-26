#ifndef UNORDERED_SET_ITERATOR_HPP
#define UNORDERED_SET_ITERATOR_HPP

#include <cstddef>
#include <forward_list>
#include <functional>

template <typename Key, typename Hash, typename KeyEqual>
class unordered_set;

template <typename Key, typename Hash, typename KeyEqual>
class unordered_set_const_iterator;

template <typename Key,
          typename Hash = std::hash<Key>,
          typename KeyEqual = std::equal_to<Key>>
class unordered_set_iterator {
public:
    unordered_set_iterator();

    Key& operator*() const;
    Key* operator->() const;

    unordered_set_iterator& operator++();
    unordered_set_iterator operator++(int);

    bool operator==(const unordered_set_iterator& other) const;
    bool operator!=(const unordered_set_iterator& other) const;

private:
    friend class unordered_set<Key, Hash, KeyEqual>;
    friend class unordered_set_const_iterator<Key, Hash, KeyEqual>;

    unordered_set<Key, Hash, KeyEqual>* set_;
    std::size_t bucket_;
    typename std::forward_list<Key>::iterator list_it_;

    unordered_set_iterator(unordered_set<Key, Hash, KeyEqual>* set,
                           std::size_t bucket,
                           typename std::forward_list<Key>::iterator list_it);
};

template <typename Key,
          typename Hash = std::hash<Key>,
          typename KeyEqual = std::equal_to<Key>>
class unordered_set_const_iterator {
public:
    unordered_set_const_iterator();
    unordered_set_const_iterator(const unordered_set_iterator<Key, Hash, KeyEqual>& it);

    const Key& operator*() const;
    const Key* operator->() const;

    unordered_set_const_iterator& operator++();
    unordered_set_const_iterator operator++(int);

    bool operator==(const unordered_set_const_iterator& other) const;
    bool operator!=(const unordered_set_const_iterator& other) const;

private:
    friend class unordered_set<Key, Hash, KeyEqual>;

    const unordered_set<Key, Hash, KeyEqual>* set_;
    std::size_t bucket_;
    typename std::forward_list<Key>::const_iterator list_it_;

    unordered_set_const_iterator(const unordered_set<Key, Hash, KeyEqual>* set,
                                 std::size_t bucket,
                                 typename std::forward_list<Key>::const_iterator list_it);
};

#endif
