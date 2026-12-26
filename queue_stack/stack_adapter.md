# Stack Adapter (ForwardList-ով)

## Ի՞նչ է stack-ը

Stack-ը աշխատում է **LIFO** սկզբունքով (last in, first out). վերջին ավելացված տարրը հանվում է առաջինը, ինչպես ափսեների կույտում։

```
top -> [3] -> [2] -> [1]
```

Adapter-ն ինքը տարրեր չի պահում, այլ կանչում է `ForwardList`-ի մեթոդները։ Stack-ի գագաթը list-ի սկիզբն է։

## Հայտարարություն

```cpp
#pragma once

#include <cstddef>
#include "ForwardList.hpp"

template <typename T>
class Stack {
public:
    void push(const T& value);   // ավելացնել գագաթին
    void pop();                  // հեռացնել գագաթի տարրը

    T& top();
    const T& top() const;

    bool empty() const;
    std::size_t size() const;
    void swap(Stack<T>& other);

private:
    ForwardList<T> data;
};
```

## Ո՞ր մեթոդն օգտագործել

| Stack   | ForwardList    | Բարդություն |
|---------|----------------|-------------|
| `push`  | `push_front`   | O(1) |
| `pop`   | `pop_front`    | O(1) |
| `top`   | `front`        | O(1) |
| `empty` | `empty`        | O(1) |
| `size`  | `size`         | O(1) |
| `swap`  | `swap`         | O(1) |

## Թեստեր

1. Նոր stack. `empty()`-ն `true` է, `size()`-ը՝ `0`։
2. push 1, 2, 3. `top()`-ը `3` է, `size()`-ը՝ `3`։
3. `pop()`. `top()`-ը `2` է։
4. Պատճենիր stack-ը և պատճենին push արա. բնօրինակը չպետք է փոխվի։
5. Դատարկ stack-ի վրա `pop()`-ը և `top()`-ը exception են նետում։