# Queue Adapter with my ForwardList

A queue is **FIFO** (first in, first out). The adapter stores nothing itself: it calls methods of `ForwardList`.

## Declaration

```cpp
#pragma once

#include <cstddef>
#include "ForwardList.hpp"   // use your file's real name

template <typename T>
class Queue {
public:
    void push(const T& value);   // add to the back
    void pop();                  // remove the front

    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    bool empty() const;
    std::size_t size() const;

private:
    ForwardList<T> data;
};
```

## Which ForwardList method to use

| Queue   | ForwardList            | Cost |
|---------|------------------------|------|
| `push`  | `insert(size, value)`  | O(n) |
| `pop`   | `pop_front()`          | O(1) |
| `front` | `front()`              | O(1) |
| `back`  | `operator[]`, last index | O(n) |
| `empty` | `empty()`              | O(1) |
| `size`  | `size()`               | O(1) |

## Notes

- No copy constructor or `operator=` is needed: `ForwardList` already copies deeply.
- `pop`, `front` and `back` on an empty queue throw `std::out_of_range`, because `ForwardList` does.
- Write the definitions in the header file, because this is a template.

## Test cases

1. A new queue: `empty()` is `true`, `size()` is `0`.
2. Push 1, 2, 3: `front()` is `1`, `back()` is `3`, `size()` is `3`.
3. `pop()`: `front()` is `2`, `size()` is `2`.
4. Pop twice, then push 4: `front()` and `back()` are both `4`.
5. Copy the queue and push 5 into the copy: the original does not change.
6. `pop()` on an empty queue throws.

## Later improvement

For O(1) `push` and `back`, add a `tail` pointer and `push_back` to `ForwardList`. Every method that can change the last node must then keep `tail` correct.