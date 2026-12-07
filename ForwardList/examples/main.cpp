#include <iostream>
#include <string>
#include "ForwardList.hpp"

struct Student {
    std::string name;
    int score;
    Student(std::string n, int s) : name(std::move(n)), score(s) {}
};

template <typename T>
void print(const char* label, const ForwardList<T>& l) {
    std::cout << label << ": ";
    for (std::size_t i = 0; i < l.size(); ++i) std::cout << l[i] << ' ';
    std::cout << '\n';
}

int main() {
    ForwardList<int> list;
    list.push_front(10);
    list.push_front(20);
    list.push_front(30);
    list.pop_front();
    print("basic", list);  // 20 10

    ForwardList<int> nums{10, 20, 30};
    nums.insert(1, 15);
    print("after insert", nums);  // 10 15 20 30
    nums.erase(1);
    print("after erase", nums);   // 10 20 30
    nums.reverse();
    print("reversed", nums);      // 30 20 10

    ForwardList<Student> students;
    students.emplace_front("Anna", 95);
    students.emplace_front("David", 85);
    for (std::size_t i = 0; i < students.size(); ++i)
        std::cout << students[i].name << ": " << students[i].score << '\n';

    ForwardList<int> first{10, 20, 30};
    ForwardList<int> second = first;
    second.push_front(5);
    ForwardList<int> third = std::move(first);
    print("first (moved-from)", first);
    print("second", second);
    print("third", third);

    try {
        std::cout << third[99];
    } catch (const std::out_of_range& e) {
        std::cout << "caught: " << e.what() << '\n';
    }
}