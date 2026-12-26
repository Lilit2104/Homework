#ifndef UNORDERED_MAP_HPP
#define UNORDERED_MAP_HPP

#include "unordered_map_iterator.hpp"

#include <cstddef>
#include <forward_list>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

// Hash table of unique keys, each stored with a mapped value.
// Collisions go in a forward_list for that bucket.
// Each node is std::pair<const Key, T>. Pairs are reached through iterators.
// Hash picks the bucket from the key. KeyEqual decides whether two keys are the same.
// If KeyEqual says two keys are equal, Hash must give them the same bucket.
// The mapped value is not hashed and is not compared.
template <typename Key, typename T, typename Hash = std::hash<Key>,
          typename KeyEqual = std::equal_to<Key>>
class unordered_map {
public:
    // Copy is the default. Move swaps, so the moved-from map stays usable.
    unordered_map(const unordered_map&) = default;
    unordered_map& operator=(const unordered_map&) = default;

    unordered_map(unordered_map&& other) : unordered_map() { swap_with(other); }

    unordered_map& operator=(unordered_map&& other) {
        if (this != &other) {
            swap_with(other);
            other.clear();
        }
        return *this;
    }

    // Empty map with a small default number of buckets.
    // Usage: unordered_map<std::string, int> map;
    unordered_map();

    // Empty map with exactly bucket_count buckets.
    // Usage: unordered_map<std::string, int> map(16);
    explicit unordered_map(std::size_t bucket_count);

    // Iterator to the first pair. Skips empty buckets.
    // Usage: for (auto it = map.begin(); it != map.end(); ++it)
    unordered_map_iterator<Key, T, Hash, KeyEqual> begin();

    // Past-the-end iterator. It does not refer to a pair.
    // Usage: while (it != map.end())
    unordered_map_iterator<Key, T, Hash, KeyEqual> end();

    // Same as begin(), for a const map. The pair cannot be changed.
    // Usage: auto it = const_map.begin();
    unordered_map_const_iterator<Key, T, Hash, KeyEqual> begin() const;

    // Past-the-end const iterator.
    // Usage: it != const_map.end()
    unordered_map_const_iterator<Key, T, Hash, KeyEqual> end() const;

    // Const iterator to the first pair, even when the map itself is not const.
    // Usage: auto it = map.cbegin();
    unordered_map_const_iterator<Key, T, Hash, KeyEqual> cbegin() const;

    // Past-the-end const iterator.
    // Usage: it != map.cend()
    unordered_map_const_iterator<Key, T, Hash, KeyEqual> cend() const;

    // True when the map holds no pairs.
    // Usage: if (map.empty())
    bool empty() const;

    // How many pairs are stored.
    // Usage: std::size_t n = map.size();
    std::size_t size() const;

    // Insert value when no equal key is already stored.
    // The bool is true if a new pair was added, false if the key was already present.
    // The iterator points at the new pair, or at the pair that was already stored.
    // An existing mapped value is left unchanged.
    // Usage: auto result = map.insert({key, value});
    std::pair<unordered_map_iterator<Key, T, Hash, KeyEqual>, bool> insert(
        const std::pair<const Key, T>& value);

    // Mapped value for key. If key is absent, insert it with a default-constructed T.
    // Usage: map[key] = value;
    T& operator[](const Key& key);

    // Mapped value for key. The key must already be stored.
    // Usage: int value = map.at(key);
    T& at(const Key& key);

    // Same lookup on a const map. The key must already be stored.
    // Usage: int value = const_map.at(key);
    const T& at(const Key& key) const;

    // Remove the pair whose key is equal to key.
    // Returns 1 when a pair was removed, 0 when the key was not present.
    // forward_list erases with erase_after, so walk from before_begin().
    // Usage: map.erase(key);
    std::size_t erase(const Key& key);

    // Remove the pair pos points at. pos must be a real position, not end().
    // Returns an iterator to the next pair, or end() when pos was the last pair.
    // Usage: it = map.erase(it);
    unordered_map_iterator<Key, T, Hash, KeyEqual> erase(
        unordered_map_iterator<Key, T, Hash, KeyEqual> pos);

    // Remove every pair. The bucket list can stay allocated.
    // Usage: map.clear();
    void clear();

    // Iterator to the pair whose key is equal to key, or end() when it is absent.
    // Hash selects the bucket. KeyEqual compares the keys in that list.
    // Usage: auto it = map.find(key);
    unordered_map_iterator<Key, T, Hash, KeyEqual> find(const Key& key);

    // Same search on a const map.
    // Usage: auto it = const_map.find(key);
    unordered_map_const_iterator<Key, T, Hash, KeyEqual> find(const Key& key) const;

    // True when find(key) would not return end().
    // Usage: if (map.contains(key))
    bool contains(const Key& key) const;

    // Number of buckets, including empty ones.
    // Usage: std::size_t n = map.bucket_count();
    std::size_t bucket_count() const;

    // size() / bucket_count(). How full the table is.
    // Usage: float load = map.load_factor();
    float load_factor() const;

    // The load at which insert should grow the table.
    // Usage: float limit = map.max_load_factor();
    float max_load_factor() const;

    // Change that limit. A smaller limit grows the table sooner.
    // Usage: map.max_load_factor(0.75f);
    void max_load_factor(float value);

    // Rebuild the table with at least count buckets and place every pair again.
    // Usage: map.rehash(map.bucket_count() * 2);
    void rehash(std::size_t count);

private:
    void swap_with(unordered_map& other) {
        buckets_.swap(other.buckets_);
        std::swap(size_, other.size_);
        std::swap(max_load_factor_, other.max_load_factor_);
        std::swap(hash_, other.hash_);
        std::swap(equal_, other.equal_);
    }

    friend class unordered_map_iterator<Key, T, Hash, KeyEqual>;
    friend class unordered_map_const_iterator<Key, T, Hash, KeyEqual>;

    // buckets_[i] is the chain of pairs whose key hashes to i.
    std::vector<std::forward_list<std::pair<const Key, T>>> buckets_;

    // Number of pairs, not the number of buckets.
    std::size_t size_;

    // insert and operator[] call grow_if_needed when the load would pass this.
    float max_load_factor_;

    // Callable object. hash_(key) picks the bucket together with bucket_of.
    Hash hash_;

    // Callable object. equal_(a, b) is true when a and b are the same key.
    // Default is std::equal_to<Key>, which uses operator==.
    KeyEqual equal_;

    // Bucket index for key: hash_(key) % bucket_count().
    std::size_t bucket_of(const Key& key) const;

    // rehash when another insert would push load_factor above max_load_factor_.
    void grow_if_needed();
};

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_iterator<Key, T, Hash, KeyEqual>::unordered_map_iterator()
    : map_(nullptr), bucket_(0), list_it_() {}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_iterator<Key, T, Hash, KeyEqual>::unordered_map_iterator(
    unordered_map<Key, T, Hash, KeyEqual>* m, std::size_t b,
    typename std::forward_list<std::pair<const Key, T>>::iterator l)
    : map_(m), bucket_(b), list_it_(l) {}

template <class Key, class T, class Hash, class KeyEqual>
std::pair<const Key, T>& unordered_map_iterator<Key, T, Hash, KeyEqual>::operator*()
    const {
    return *list_it_;
}

template <class Key, class T, class Hash, class KeyEqual>
std::pair<const Key, T>* unordered_map_iterator<Key, T, Hash, KeyEqual>::operator->()
    const {
    return &*list_it_;
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_iterator<Key, T, Hash, KeyEqual>&
unordered_map_iterator<Key, T, Hash, KeyEqual>::operator++() {
    if (!map_ || bucket_ >= map_->buckets_.size())
        return *this;
    ++list_it_;
    if (list_it_ != map_->buckets_[bucket_].end())
        return *this;
    std::size_t n = bucket_ + 1;
    while (n < map_->buckets_.size() && map_->buckets_[n].empty())
        ++n;
    bucket_ = n;
    if (n < map_->buckets_.size())
        list_it_ = map_->buckets_[n].begin();
    else
        list_it_ = typename std::forward_list<std::pair<const Key, T>>::iterator();
    return *this;
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_iterator<Key, T, Hash, KeyEqual>
unordered_map_iterator<Key, T, Hash, KeyEqual>::operator++(int) {
    auto c = *this;
    ++*this;
    return c;
}

template <class Key, class T, class Hash, class KeyEqual>
bool unordered_map_iterator<Key, T, Hash, KeyEqual>::operator==(
    const unordered_map_iterator& o) const {
    if (map_ != o.map_)
        return false;
    if (!map_)
        return true;
    auto n = map_->buckets_.size();
    if (bucket_ >= n || o.bucket_ >= n)
        return bucket_ >= n && o.bucket_ >= n;
    return bucket_ == o.bucket_ && list_it_ == o.list_it_;
}

template <class Key, class T, class Hash, class KeyEqual>
bool unordered_map_iterator<Key, T, Hash, KeyEqual>::operator!=(
    const unordered_map_iterator& o) const {
    return !(*this == o);
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>::unordered_map_const_iterator()
    : map_(nullptr), bucket_(0), list_it_() {}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>::unordered_map_const_iterator(
    const unordered_map<Key, T, Hash, KeyEqual>* m, std::size_t b,
    typename std::forward_list<std::pair<const Key, T>>::const_iterator l)
    : map_(m), bucket_(b), list_it_(l) {}

template <class Key, class T, class Hash, class KeyEqual>
const std::pair<const Key, T>&
unordered_map_const_iterator<Key, T, Hash, KeyEqual>::operator*() const {
    return *list_it_;
}

template <class Key, class T, class Hash, class KeyEqual>
const std::pair<const Key, T>*
unordered_map_const_iterator<Key, T, Hash, KeyEqual>::operator->() const {
    return &*list_it_;
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>&
unordered_map_const_iterator<Key, T, Hash, KeyEqual>::operator++() {
    if (!map_ || bucket_ >= map_->buckets_.size())
        return *this;
    ++list_it_;
    if (list_it_ != map_->buckets_[bucket_].end())
        return *this;
    std::size_t n = bucket_ + 1;
    while (n < map_->buckets_.size() && map_->buckets_[n].empty())
        ++n;
    bucket_ = n;
    if (n < map_->buckets_.size())
        list_it_ = map_->buckets_[n].begin();
    else
        list_it_ = typename std::forward_list<std::pair<const Key, T>>::const_iterator();
    return *this;
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>::operator++(int) {
    auto c = *this;
    ++*this;
    return c;
}

template <class Key, class T, class Hash, class KeyEqual>
bool unordered_map_const_iterator<Key, T, Hash, KeyEqual>::operator==(
    const unordered_map_const_iterator& o) const {
    if (map_ != o.map_)
        return false;
    if (!map_)
        return true;
    auto n = map_->buckets_.size();
    if (bucket_ >= n || o.bucket_ >= n)
        return bucket_ >= n && o.bucket_ >= n;
    return bucket_ == o.bucket_ && list_it_ == o.list_it_;
}

template <class Key, class T, class Hash, class KeyEqual>
bool unordered_map_const_iterator<Key, T, Hash, KeyEqual>::operator!=(
    const unordered_map_const_iterator& o) const {
    return !(*this == o);
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>::unordered_map_const_iterator(
    const unordered_map_iterator<Key, T, Hash, KeyEqual>& i)
    : map_(i.map_), bucket_(i.bucket_), list_it_(i.list_it_) {}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::unordered_map()
    : buckets_(11), size_(0), max_load_factor_(1.0f) {}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::unordered_map(std::size_t n)
    : buckets_(n == 0 ? 1 : n), size_(0), max_load_factor_(1.0f) {}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_iterator<Key, T, Hash, KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::begin() {
    for (std::size_t i = 0; i < buckets_.size(); ++i)
        if (!buckets_[i].empty())
            return {this, i, buckets_[i].begin()};
    return end();
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_iterator<Key, T, Hash, KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::end() {
    return {this, buckets_.size(), {}};
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_iterator<Key, T, Hash, KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::find(const Key& k) {
    auto b = bucket_of(k);
    for (auto i = buckets_[b].begin(); i != buckets_[b].end(); ++i)
        if (equal_(i->first, k))
            return {this, b, i};
    return end();
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::begin() const {
    for (std::size_t i = 0; i < buckets_.size(); ++i)
        if (!buckets_[i].empty())
            return {this, i, buckets_[i].begin()};
    return end();
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::end() const {
    return {this, buckets_.size(), {}};
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::find(const Key& k) const {
    auto b = bucket_of(k);
    for (auto i = buckets_[b].begin(); i != buckets_[b].end(); ++i)
        if (equal_(i->first, k))
            return {this, b, i};
    return end();
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::cbegin() const {
    return begin();
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_const_iterator<Key, T, Hash, KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::cend() const {
    return end();
}

template <class Key, class T, class Hash, class KeyEqual>
bool unordered_map<Key, T, Hash, KeyEqual>::empty() const {
    return size_ == 0;
}

template <class Key, class T, class Hash, class KeyEqual>
std::size_t unordered_map<Key, T, Hash, KeyEqual>::size() const {
    return size_;
}

template <class Key, class T, class Hash, class KeyEqual>
std::pair<unordered_map_iterator<Key, T, Hash, KeyEqual>, bool>
unordered_map<Key, T, Hash, KeyEqual>::insert(const std::pair<const Key, T>& v) {
    auto b = bucket_of(v.first);
    for (auto i = buckets_[b].begin(); i != buckets_[b].end(); ++i)
        if (equal_(i->first, v.first))
            return {{this, b, i}, false};
    grow_if_needed();
    b = bucket_of(v.first);
    buckets_[b].push_front(v);
    ++size_;
    return {{this, b, buckets_[b].begin()}, true};
}

template <class Key, class T, class Hash, class KeyEqual>
T& unordered_map<Key, T, Hash, KeyEqual>::operator[](const Key& k) {
    auto i = find(k);
    if (i != end())
        return i->second;
    grow_if_needed();
    auto b = bucket_of(k);
    buckets_[b].push_front(std::pair<const Key, T>(k, T{}));
    ++size_;
    return buckets_[b].begin()->second;
}

template <class Key, class T, class Hash, class KeyEqual>
T& unordered_map<Key, T, Hash, KeyEqual>::at(const Key& k) {
    auto i = find(k);
    if (i == end())
        throw std::out_of_range("unordered_map::at: key not found");
    return i->second;
}

template <class Key, class T, class Hash, class KeyEqual>
const T& unordered_map<Key, T, Hash, KeyEqual>::at(const Key& k) const {
    auto i = find(k);
    if (i == end())
        throw std::out_of_range("unordered_map::at: key not found");
    return i->second;
}

template <class Key, class T, class Hash, class KeyEqual>
std::size_t unordered_map<Key, T, Hash, KeyEqual>::erase(const Key& k) {
    auto& c = buckets_[bucket_of(k)];
    auto p = c.before_begin();
    for (auto i = c.begin(); i != c.end(); p = i++)
        if (equal_(i->first, k)) {
            c.erase_after(p);
            --size_;
            return 1;
        }
    return 0;
}

template <class Key, class T, class Hash, class KeyEqual>
unordered_map_iterator<Key, T, Hash, KeyEqual>
unordered_map<Key, T, Hash, KeyEqual>::erase(
    unordered_map_iterator<Key, T, Hash, KeyEqual> pos) {
    auto n = pos;
    ++n;
    auto& c = buckets_[pos.bucket_];
    auto p = c.before_begin();
    for (auto i = c.begin(); i != pos.list_it_; ++i)
        p = i;
    c.erase_after(p);
    --size_;
    return n;
}

template <class Key, class T, class Hash, class KeyEqual>
void unordered_map<Key, T, Hash, KeyEqual>::clear() {
    for (auto& c : buckets_)
        c.clear();
    size_ = 0;
}

template <class Key, class T, class Hash, class KeyEqual>
bool unordered_map<Key, T, Hash, KeyEqual>::contains(const Key& k) const {
    return find(k) != end();
}

template <class Key, class T, class Hash, class KeyEqual>
std::size_t unordered_map<Key, T, Hash, KeyEqual>::bucket_count() const {
    return buckets_.size();
}

template <class Key, class T, class Hash, class KeyEqual>
float unordered_map<Key, T, Hash, KeyEqual>::load_factor() const {
    return float(size_) / float(buckets_.size());
}

template <class Key, class T, class Hash, class KeyEqual>
float unordered_map<Key, T, Hash, KeyEqual>::max_load_factor() const {
    return max_load_factor_;
}

template <class Key, class T, class Hash, class KeyEqual>
void unordered_map<Key, T, Hash, KeyEqual>::max_load_factor(float v) {
    if (v > 0)
        max_load_factor_ = v;
}

template <class Key, class T, class Hash, class KeyEqual>
void unordered_map<Key, T, Hash, KeyEqual>::rehash(std::size_t count) {
    auto n = count == 0 ? 1 : count;
    std::vector<std::forward_list<std::pair<const Key, T>>> nb(n);
    for (auto& c : buckets_)
        while (!c.empty()) {
            auto b = hash_(c.begin()->first) % n;
            nb[b].splice_after(nb[b].before_begin(), c, c.before_begin());
        }
    buckets_.swap(nb);
}

template <class Key, class T, class Hash, class KeyEqual>
std::size_t unordered_map<Key, T, Hash, KeyEqual>::bucket_of(const Key& k) const {
    return hash_(k) % buckets_.size();
}

template <class Key, class T, class Hash, class KeyEqual>
void unordered_map<Key, T, Hash, KeyEqual>::grow_if_needed() {
    auto old = buckets_.size();
    if (float(size_ + 1) / float(old) <= max_load_factor_)
        return;
    auto n = old * 2;
    if (max_load_factor_ > 0) {
        float x = float(size_ + 1) / max_load_factor_;
        auto need = std::size_t(x);
        if (float(need) < x)
            ++need;
        if (need > n)
            n = need;
    }
    if (n <= old)
        n = old + 1;
    rehash(n);
}
#endif