# ForwardList<T>. Ընդհանրական միայնակ կապակցված ցուցակ (C++17)

Header-only կաղապարային (template) գրադարան, ոգեշնչված `std::forward_list`-ից, բայց լրացված ինդեքսով հասանելիությամբ (`operator[]`, `insert(index, v)`, `erase(index)`):

## Կառուցվածք

```
ForwardList/
  include/ForwardList.hpp   գրադարանը
  tests/ForwardListTests.cpp թեստերը
  examples/main.cpp         ցուցադրական ծրագիր
  CMakeLists.txt
  README.md
```

Յուրաքանչյուր հանգույց (node) պահում է `T` տիպի արժեք և `next` ցուցիչ։ Վերջին հանգույցի `next`-ը `nullptr` է։ Ցուցակը ինքն է տիրապետում հանգույցներին (raw pointer-ներ) և ազատում է դրանք իտերատիվ ձևով (առանց ռեկուրսիայի)։

## Կառուցում և գործարկում

```bash
cmake -S . -B build
cmake --build build
./build/demo          # ցուցադրական ծրագիր
ctest --test-dir build --output-on-failure   # թեստեր (կամ ./build/tests)
```

CMake-ի փոխարեն (օրինակ՝ sanitizer-ներով).

```bash
g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined -Iinclude tests/ForwardListTests.cpp -o tests && ./tests
g++ -std=c++17 -Iinclude examples/main.cpp -o demo && ./demo
```

## Օգտագործման օրինակ

```cpp
#include "ForwardList.hpp"

ForwardList<int> list{10, 20, 30};
list.insert(1, 15);        // 10 15 20 30
list.erase(1);             // 10 20 30
list.reverse();            // 30 20 10
for (std::size_t i = 0; i < list.size(); ++i)
    std::cout << list[i] << ' ';

ForwardList<Student> s;
s.emplace_front("Anna", 95);   // կառուցում է տեղում, առանց պատճենի
```

## Նախապայմաններ և բացառություններ

| Գործողություն | Նախապայման | Խախտման դեպքում |
|---|---|---|
| `front()` | `!empty()` | `std::out_of_range` |
| `pop_front()` | `!empty()` | `std::out_of_range` |
| `operator[](i)` | `i < size()` | `std::out_of_range` |
| `erase(i)` | `i < size()` | `std::out_of_range` |
| `insert(i, v)` | `i <= size()` | `std::out_of_range` |

Ձախողված գործողությունից հետո ցուցակը մնում է վավեր և անփոփոխ։ Օրինակ՝ `insert`-ը նախ ստեղծում է հանգույցը և միայն հետո կապում այն, իսկ պատճենման վերագրումը օգտագործում է copy-and-swap (ուժեղ երաշխիք)։ Ռեսուրսի արտահոսք չկա, եթե `T`-ի կառուցումը կամ պատճենումը բացառություն նետի։

Յուրաքանչյուր գործողություն պահանջում է `T`-ից միայն այն, ինչ իրեն պետք է. `remove` → `operator==`, պատճենում → copy-constructible, իսկ `emplace_front`, `push_front(T&&)`, `insert(i, T&&)` աշխատում են նաև move-only (`std::unique_ptr`) և առանց default constructor տիպերի հետ։

## Բարդություններ

`n`՝ տարրերի քանակ, `m`՝ նպատակակետի սկզբնական չափ, `i`՝ ինդեքս։

| Գործողություն | Ժամանակ | Լրացուցիչ հիշողություն |
|---|---|---|
| Default կառուցում, move կառուցում | Θ(1) | Θ(1) |
| Initializer-list / copy կառուցում | Θ(n) | Θ(1)* |
| Copy վերագրում | Θ(n+m) | Θ(1)* |
| Move վերագրում | Θ(m) | Θ(1) |
| `front`, `empty`, `size` | Θ(1) | Θ(1) |
| `push_front`, `pop_front`, `emplace_front` | Θ(1) | Θ(1) |
| `operator[](i)`, `insert(i, v)`, `erase(i)` | Θ(i+1), լավագույնը Θ(1), վատագույնը Θ(n) | Θ(1) |
| `remove`, `reverse`, `clear`, դեստրուկտոր | Θ(n) | Θ(1) |
| Լրիվ անցում `operator[]`-ով ցիկլում | Θ(n²) | Θ(1) |

\* Չի հաշվում արդյունքի համար ստեղծվող հանգույցները (Θ(n) նոր հանգույց)։

`size()`-ը Θ(1) է, քանի որ տարրերի քանակը պահվում է առանձին։ Ներքին գործողությունները անցնում են հանգույցների հղումներով ուղղակիորեն, այլ ոչ թե կրկնվող `operator[]`-ով։

## Ինվարիանտներ

Յուրաքանչյուր հանգույց հասանելի է `head`-ից, ցիկլեր չկան, վերջին `next == nullptr`, պահվող `size` = հասանելի հանգույցների թիվ, ոչ մի հանգույց չի կորչում։ `reverse()`-ը պահպանում է հանգույցների ինքնությունը (ոչ հատկացում, ոչ պատճեն)։

## Լրացուցիչ

Ավելացված է `swap()` (ընտրովի ընդլայնում)։ `remove(value)`-ը անվտանգ է նաև այն դեպքում, երբ `value`-ն հղում է ցուցակի սեփական տարրին։