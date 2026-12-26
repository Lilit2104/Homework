#include <iostream>
#include <string>
#include "DoublyLinkedList.hpp"

void print(const std::string& title, const DoublyLinkedList<int>& list)
{
    std::cout << title << ": ";
    for (const auto& x : list) {
        std::cout << x << ' ';
    }
    std::cout << "(size " << list.size() << ")\n";
}

int main()
{
    DoublyLinkedList<int> list{10, 20, 30};
    print("start", list);

    list.push_front(5);
    list.push_back(40);
    print("push", list);

    auto it = list.begin();
    ++it;                       
    list.insert(it, 7);
    print("insert 7", list);

    it = list.erase(it);      
    print("erase 10", list);
    std::cout << "next element: " << *it << '\n';

    list.pop_front();
    list.pop_back();
    print("pop", list);

    list.reverse();
    print("reverse", list);

    list.remove(20);
    print("remove 20", list);

    DoublyLinkedList<int> copy = list;
    copy.push_back(100);
    print("original", list);
    print("copy", copy);

    std::cout << "front " << list.front() << ", back " << list.back() << '\n';

    list.clear();
    std::cout << std::boolalpha << "empty: " << list.empty() << '\n';

    try {
        list.pop_front();
    } catch (const std::out_of_range& e) {
        std::cout << "error: " << e.what() << '\n';
    }
}