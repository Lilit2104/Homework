#ifndef UNORDERED_MAP_ITERATOR_HPP
#define UNORDERED_MAP_ITERATOR_HPP

#include <cstddef>
#include <forward_list>
#include <functional>
#include <utility>

template <typename Key, typename T, typename Hash, typename KeyEqual>
class unordered_map;

template <typename Key, typename T, typename Hash, typename KeyEqual>
class unordered_map_const_iterator;

// One position in the map.
// map_ is the table, bucket_ is the chain index, list_it_ is the node in that chain.
// Each node is std::pair<const Key, T>: the key stays fixed, the mapped value can change.
// A real position always refers to a pair. The past-the-end position has
// bucket_ == map_->buckets_.size(), and list_it_ is not used.
template <typename Key,
          typename T,
          typename Hash = std::hash<Key>,
          typename KeyEqual = std::equal_to<Key>>
class unordered_map_iterator {
public:
    // Points at nothing. map_ is nullptr.
    // Usage: unordered_map_iterator<std::string, int> it;
    // Two default iterators compare equal. Do not dereference or increment one.
    unordered_map_iterator();

    // The pair at this position. The key is const, the mapped value is not.
    // Valid only for a real position, not end().
    // Usage: it->second = 10;
    std::pair<const Key, T>& operator*() const;

    // Address of that same pair.
    // Usage: it->first, it->second
    std::pair<const Key, T>* operator->() const;

    // Move to the next pair and return this iterator.
    // Advances inside the current forward_list. At the end of that list, skips
    // every empty bucket. After the last pair, the iterator becomes past-the-end.
    // Usage: ++it;
    unordered_map_iterator& operator++();

    // Return the current position, then move to the next pair.
    // Usage: auto previous = it++;
    unordered_map_iterator operator++(int);

    // True when both iterators name the same pair, or both are past the end
    // of the same map. Two default iterators are also equal.
    // Do not compare list_it_ when either iterator is past the end or default.
    // Usage: if (it == other)
    bool operator==(const unordered_map_iterator& other) const;

    // The opposite of operator==.
    // Usage: while (it != map.end())
    bool operator!=(const unordered_map_iterator& other) const;

private:
    friend class unordered_map<Key, T, Hash, KeyEqual>;
    friend class unordered_map_const_iterator<Key, T, Hash, KeyEqual>;

    // Table being walked. nullptr for a default iterator.
    unordered_map<Key, T, Hash, KeyEqual>* map_;

    // Current bucket. Equal to buckets_.size() when this is past the end.
    std::size_t bucket_;

    // Node inside buckets_[bucket_]. Unused for a past-the-end iterator.
    // typename is required because iterator depends on Key and T.
    typename std::forward_list<std::pair<const Key, T>>::iterator list_it_;

    // Built only by unordered_map, for begin(), end(), find(), and insert().
    unordered_map_iterator(unordered_map<Key, T, Hash, KeyEqual>* map,
                           std::size_t bucket,
                           typename std::forward_list<std::pair<const Key, T>>::iterator list_it);
};

// Same walk as unordered_map_iterator, but neither the key nor the mapped value
// can be changed. operator* returns const std::pair<const Key, T>&.
template <typename Key,
          typename T,
          typename Hash = std::hash<Key>,
          typename KeyEqual = std::equal_to<Key>>
class unordered_map_const_iterator {
public:
    // Points at nothing. Same rules as the mutable default constructor.
    // Usage: unordered_map_const_iterator<std::string, int> it;
    unordered_map_const_iterator();

    // Copy a mutable iterator. A forward_list iterator converts to its const iterator.
    // Usage: unordered_map_const_iterator<std::string, int> cit = it;
    unordered_map_const_iterator(const unordered_map_iterator<Key, T, Hash, KeyEqual>& it);

    // The pair at this position, read only.
    // Usage: const auto& entry = *cit;
    const std::pair<const Key, T>& operator*() const;

    // Address of that pair, read only.
    // Usage: cit->first, cit->second
    const std::pair<const Key, T>* operator->() const;

    // Move to the next pair. Skips empty buckets, same as the mutable iterator.
    // Usage: ++cit;
    unordered_map_const_iterator& operator++();

    // Return the current position, then move forward.
    // Usage: auto previous = cit++;
    unordered_map_const_iterator operator++(int);

    // True when both const iterators name the same pair, or both are past the end.
    // Usage: if (cit == other)
    bool operator==(const unordered_map_const_iterator& other) const;

    // The opposite of operator==.
    // Usage: while (cit != map.end())
    bool operator!=(const unordered_map_const_iterator& other) const;

private:
    friend class unordered_map<Key, T, Hash, KeyEqual>;

    // Table being walked. const, so the pairs cannot be changed through this iterator.
    const unordered_map<Key, T, Hash, KeyEqual>* map_;

    // Current bucket. Equal to buckets_.size() when this is past the end.
    std::size_t bucket_;

    // Const node inside buckets_[bucket_]. Unused for a past-the-end iterator.
    typename std::forward_list<std::pair<const Key, T>>::const_iterator list_it_;

    // Built only by unordered_map, for begin(), end(), and find() on a const map.
    unordered_map_const_iterator(const unordered_map<Key, T, Hash, KeyEqual>* map,
                                 std::size_t bucket,
                                 typename std::forward_list<std::pair<const Key, T>>::const_iterator list_it);
};

#endif
