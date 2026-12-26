#ifndef UNORDERED_SET_HPP
#define UNORDERED_SET_HPP

#include "iterator.hpp"

#include <cmath>
#include <cstddef>
#include <forward_list>
#include <functional>
#include <utility>
#include <vector>


template <typename Key,
          typename Hash = std::hash<Key>,
          typename KeyEqual = std::equal_to<Key>>
class unordered_set {
public:
    unordered_set();
    explicit unordered_set(std::size_t bucket_count);

    unordered_set_iterator<Key, Hash, KeyEqual> begin();
    unordered_set_iterator<Key, Hash, KeyEqual> end();
    unordered_set_const_iterator<Key, Hash, KeyEqual> begin() const;
    unordered_set_const_iterator<Key, Hash, KeyEqual> end() const;
    unordered_set_const_iterator<Key, Hash, KeyEqual> cbegin() const;
    unordered_set_const_iterator<Key, Hash, KeyEqual> cend() const;

    bool empty() const;
    std::size_t size() const;

    std::pair<unordered_set_iterator<Key, Hash, KeyEqual>, bool> insert(const Key& value);
    std::size_t erase(const Key& key);
    unordered_set_iterator<Key, Hash, KeyEqual> erase(
        unordered_set_iterator<Key, Hash, KeyEqual> pos);
    void clear();

    unordered_set_iterator<Key, Hash, KeyEqual> find(const Key& key);
    unordered_set_const_iterator<Key, Hash, KeyEqual> find(const Key& key) const;
    bool contains(const Key& key) const;

    std::size_t bucket_count() const;
    float load_factor() const;
    float max_load_factor() const;
    void max_load_factor(float value);
    void rehash(std::size_t count);

private:
    friend class unordered_set_iterator<Key, Hash, KeyEqual>;
    friend class unordered_set_const_iterator<Key, Hash, KeyEqual>;

    std::vector<std::forward_list<Key>> buckets_;
    std::size_t size_;
    float max_load_factor_;
    Hash hash_;
    KeyEqual equal_;

    std::size_t bucket_of(const Key& key) const;
    void grow_if_needed();
};



template <typename Key, typename Hash, typename KeyEqual>
unordered_set<Key, Hash, KeyEqual>::unordered_set() : unordered_set(8) {}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set<Key, Hash, KeyEqual>::unordered_set(std::size_t bucket_count)
    : buckets_(bucket_count == 0 ? 1 : bucket_count), size_(0), max_load_factor_(1.0f) {}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_iterator<Key, Hash, KeyEqual> unordered_set<Key, Hash, KeyEqual>::begin() {
    for (std::size_t i = 0; i < buckets_.size(); ++i)
        if (!buckets_[i].empty())
            return {this, i, buckets_[i].begin()};
    return end();
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_iterator<Key, Hash, KeyEqual> unordered_set<Key, Hash, KeyEqual>::end() {
    return {this, buckets_.size(), {}};
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual> unordered_set<Key, Hash, KeyEqual>::begin() const {
    for (std::size_t i = 0; i < buckets_.size(); ++i)
        if (!buckets_[i].empty())
            return {this, i, buckets_[i].begin()};
    return end();
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual> unordered_set<Key, Hash, KeyEqual>::end() const {
    return {this, buckets_.size(), {}};
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual> unordered_set<Key, Hash, KeyEqual>::cbegin() const {
    return begin();
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual> unordered_set<Key, Hash, KeyEqual>::cend() const {
    return end();
}

template <typename Key, typename Hash, typename KeyEqual>
bool unordered_set<Key, Hash, KeyEqual>::empty() const { return size_ == 0; }

template <typename Key, typename Hash, typename KeyEqual>
std::size_t unordered_set<Key, Hash, KeyEqual>::size() const { return size_; }

template <typename Key, typename Hash, typename KeyEqual>
std::pair<unordered_set_iterator<Key, Hash, KeyEqual>, bool>
unordered_set<Key, Hash, KeyEqual>::insert(const Key& value) {
    auto found = find(value);
    if (found != end()) return {found, false};

    grow_if_needed();                       
    std::size_t b = bucket_of(value);
    buckets_[b].push_front(value);
    ++size_;
    return {{this, b, buckets_[b].begin()}, true};
}

template <typename Key, typename Hash, typename KeyEqual>
std::size_t unordered_set<Key, Hash, KeyEqual>::erase(const Key& key) {
    auto& chain = buckets_[bucket_of(key)];
    auto prev = chain.before_begin();
    for (auto it = chain.begin(); it != chain.end(); prev = it++) {
        if (equal_(*it, key)) {
            chain.erase_after(prev);
            --size_;
            return 1;
        }
    }
    return 0;
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_iterator<Key, Hash, KeyEqual>
unordered_set<Key, Hash, KeyEqual>::erase(unordered_set_iterator<Key, Hash, KeyEqual> pos) {
    auto next = pos;
    ++next;                                 

    auto& chain = buckets_[pos.bucket_];
    auto prev = chain.before_begin();
    for (auto it = chain.begin(); it != pos.list_it_; ++it) prev = it;
    chain.erase_after(prev);
    --size_;
    return next;
}

template <typename Key, typename Hash, typename KeyEqual>
void unordered_set<Key, Hash, KeyEqual>::clear() {
    for (auto& chain : buckets_) chain.clear();
    size_ = 0;
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_iterator<Key, Hash, KeyEqual>
unordered_set<Key, Hash, KeyEqual>::find(const Key& key) {
    std::size_t b = bucket_of(key);
    for (auto it = buckets_[b].begin(); it != buckets_[b].end(); ++it)
        if (equal_(*it, key)) return {this, b, it};
    return end();
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual>
unordered_set<Key, Hash, KeyEqual>::find(const Key& key) const {
    std::size_t b = bucket_of(key);
    for (auto it = buckets_[b].begin(); it != buckets_[b].end(); ++it)
        if (equal_(*it, key)) return {this, b, it};
    return end();
}

template <typename Key, typename Hash, typename KeyEqual>
bool unordered_set<Key, Hash, KeyEqual>::contains(const Key& key) const {
    return find(key) != end();
}

template <typename Key, typename Hash, typename KeyEqual>
std::size_t unordered_set<Key, Hash, KeyEqual>::bucket_count() const { return buckets_.size(); }

template <typename Key, typename Hash, typename KeyEqual>
float unordered_set<Key, Hash, KeyEqual>::load_factor() const {
    return static_cast<float>(size_) / buckets_.size();
}

template <typename Key, typename Hash, typename KeyEqual>
float unordered_set<Key, Hash, KeyEqual>::max_load_factor() const { return max_load_factor_; }

template <typename Key, typename Hash, typename KeyEqual>
void unordered_set<Key, Hash, KeyEqual>::max_load_factor(float value) {
    if (value > 0) max_load_factor_ = value;  
}


template <typename Key, typename Hash, typename KeyEqual>
void unordered_set<Key, Hash, KeyEqual>::rehash(std::size_t count) {
    auto needed = static_cast<std::size_t>(std::ceil(size_ / max_load_factor_));
    if (count < needed) count = needed;
    if (count == 0) count = 1;

    std::vector<std::forward_list<Key>> fresh(count);
    for (auto& chain : buckets_) {
        while (!chain.empty()) {
            auto& dst = fresh[hash_(chain.front()) % count];
            dst.splice_after(dst.before_begin(), chain, chain.before_begin());
        }
    }
    buckets_.swap(fresh);
}

template <typename Key, typename Hash, typename KeyEqual>
std::size_t unordered_set<Key, Hash, KeyEqual>::bucket_of(const Key& key) const {
    return hash_(key) % buckets_.size();
}

template <typename Key, typename Hash, typename KeyEqual>
void unordered_set<Key, Hash, KeyEqual>::grow_if_needed() {
    std::size_t count = buckets_.size();
    if (size_ + 1 <= max_load_factor_ * count) return;
    auto needed = static_cast<std::size_t>(std::ceil((size_ + 1) / max_load_factor_));
    rehash(needed > count * 2 ? needed : count * 2);
}


template <typename Key, typename Hash, typename KeyEqual>
unordered_set_iterator<Key, Hash, KeyEqual>::unordered_set_iterator()
    : set_(nullptr), bucket_(0), list_it_() {}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_iterator<Key, Hash, KeyEqual>::unordered_set_iterator(
    unordered_set<Key, Hash, KeyEqual>* set, std::size_t bucket,
    typename std::forward_list<Key>::iterator list_it)
    : set_(set), bucket_(bucket), list_it_(list_it) {}

template <typename Key, typename Hash, typename KeyEqual>
Key& unordered_set_iterator<Key, Hash, KeyEqual>::operator*() const { return *list_it_; }

template <typename Key, typename Hash, typename KeyEqual>
Key* unordered_set_iterator<Key, Hash, KeyEqual>::operator->() const { return &*list_it_; }

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_iterator<Key, Hash, KeyEqual>&
unordered_set_iterator<Key, Hash, KeyEqual>::operator++() {
    ++list_it_;
    if (list_it_ == set_->buckets_[bucket_].end()) {
        ++bucket_;
        while (bucket_ < set_->buckets_.size() && set_->buckets_[bucket_].empty()) ++bucket_;
        if (bucket_ < set_->buckets_.size()) list_it_ = set_->buckets_[bucket_].begin();
    }
    return *this;
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_iterator<Key, Hash, KeyEqual>
unordered_set_iterator<Key, Hash, KeyEqual>::operator++(int) {
    auto old = *this;
    ++*this;
    return old;
}

template <typename Key, typename Hash, typename KeyEqual>
bool unordered_set_iterator<Key, Hash, KeyEqual>::operator==(const unordered_set_iterator& other) const {
    if (set_ != other.set_ || bucket_ != other.bucket_) return false;
    if (set_ == nullptr || bucket_ == set_->buckets_.size()) return true;
    return list_it_ == other.list_it_;
}

template <typename Key, typename Hash, typename KeyEqual>
bool unordered_set_iterator<Key, Hash, KeyEqual>::operator!=(const unordered_set_iterator& other) const {
    return !(*this == other);
}



template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual>::unordered_set_const_iterator()
    : set_(nullptr), bucket_(0), list_it_() {}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual>::unordered_set_const_iterator(
    const unordered_set_iterator<Key, Hash, KeyEqual>& it)
    : set_(it.set_), bucket_(it.bucket_), list_it_(it.list_it_) {}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual>::unordered_set_const_iterator(
    const unordered_set<Key, Hash, KeyEqual>* set, std::size_t bucket,
    typename std::forward_list<Key>::const_iterator list_it)
    : set_(set), bucket_(bucket), list_it_(list_it) {}

template <typename Key, typename Hash, typename KeyEqual>
const Key& unordered_set_const_iterator<Key, Hash, KeyEqual>::operator*() const { return *list_it_; }

template <typename Key, typename Hash, typename KeyEqual>
const Key* unordered_set_const_iterator<Key, Hash, KeyEqual>::operator->() const { return &*list_it_; }

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual>&
unordered_set_const_iterator<Key, Hash, KeyEqual>::operator++() {
    ++list_it_;
    if (list_it_ == set_->buckets_[bucket_].end()) {
        ++bucket_;
        while (bucket_ < set_->buckets_.size() && set_->buckets_[bucket_].empty()) ++bucket_;
        if (bucket_ < set_->buckets_.size()) list_it_ = set_->buckets_[bucket_].begin();
    }
    return *this;
}

template <typename Key, typename Hash, typename KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual>
unordered_set_const_iterator<Key, Hash, KeyEqual>::operator++(int) {
    auto old = *this;
    ++*this;
    return old;
}

template <typename Key, typename Hash, typename KeyEqual>
bool unordered_set_const_iterator<Key, Hash, KeyEqual>::operator==(
    const unordered_set_const_iterator& other) const {
    if (set_ != other.set_ || bucket_ != other.bucket_) return false;
    if (set_ == nullptr || bucket_ == set_->buckets_.size()) return true;
    return list_it_ == other.list_it_;
}

template <typename Key, typename Hash, typename KeyEqual>
bool unordered_set_const_iterator<Key, Hash, KeyEqual>::operator!=(
    const unordered_set_const_iterator& other) const {
    return !(*this == other);
}

#endif