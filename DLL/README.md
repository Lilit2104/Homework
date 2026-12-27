# DoublyLinkedList<T>. Ընդհանրական երկկապ ցուցակ (C++17)

Header-only կաղապարային գրադարան, ոգեշնչված `std::list`-ից՝ երկկողմանի իտերատորներով։

## Կառուցվածք

```
DoublyLinkedList/
  include/DoublyLinkedList.hpp        գրադարանը
  examples/main.cpp                   ցուցադրական ծրագիր
  CMakeLists.txt
  README.md
```

Յուրաքանչյուր հանգույց պահում է `T` արժեք, `prev` և `next` ցուցիչներ։ Ցուցակը պահում է `head`, `tail` և `size`։

## CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.14)
project(DoublyLinkedList LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(demo examples/main.cpp)
target_include_directories(demo PRIVATE include)
```

## Կառուցում և գործարկում

```bash
cmake -S . -B build
cmake --build build
./build/demo
```

## Օգտագործման օրինակ

```cpp
DoublyLinkedList<int> list{10, 20, 30};
list.push_front(5);                    // 5 10 20 30
auto it = list.begin();
++it;
list.insert(it, 7);                    // 5 7 10 20 30
list.erase(it);                        // 5 7 20 30
list.reverse();                        // 30 20 7 5
for (const auto& x : list)
    std::cout << x << ' ';
```

## Մեթոդներ

- Կառուցում՝ default, initializer_list, copy, move, copy/move `operator=`, դեստրուկտոր։
- Ավելացում և հեռացում՝ `push_front`, `push_back`, `pop_front`, `pop_back`, `insert`, `erase`, `remove`, `clear`։
- Հասանելիություն՝ `front`, `back`, `begin`, `end` (նաև `const` տարբերակները)։
- Այլ՝ `empty`, `size`, `swap`, `reverse`։

## Իտերատորներ

`Iterator` և `ConstIterator`, երկկողմանի (bidirectional)՝ `*`, `->`, `++`, `--`, `==`, `!=`։

| Գործողություն | Անվավեր դարձող իտերատորներ |
|---|---|
| `insert`, `push_front`, `push_back` | ոչ մեկը |
| `erase`, `pop_front`, `pop_back`, `remove` | միայն հեռացված տարրի |
| `clear`, վերագրում, `swap`, move | բոլորը |

## Բացառություններ

| Գործողություն | Խախտում | Արդյունք |
|---|---|---|
| `front`, `back`, `pop_front`, `pop_back` | դատարկ ցուցակ | `std::out_of_range` |
| `erase(pos)` | `pos == end()` | `std::out_of_range` |
| `*end()`, `++end()`, `--begin()` | | `std::out_of_range` |
| `insert`, `erase` | ուրիշ ցուցակի իտերատոր | `std::invalid_argument` |

## Բարդություններ

| Գործողություն | Ժամանակ |
|---|---|
| `push_*`, `pop_*`, `front`, `back` | Θ(1) |
| `insert(pos)`, `erase(pos)` | Θ(1) |
| `empty`, `size`, `swap`, իտերատորի քայլ | Θ(1) |
| copy, `remove`, `reverse`, `clear` | Θ(n) |

## Ինվարիանտներ

- `head->prev == nullptr`, `tail->next == nullptr`։
- Ամեն `node->next`-ի `prev`-ը նույն `node`-ն է։
- Դատարկ ցուցակում `head == tail == nullptr`, `size == 0`։
- `size`-ը հավասար է հանգույցների թվին։