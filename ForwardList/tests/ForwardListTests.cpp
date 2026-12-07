#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include "ForwardList.hpp"

static int g_checks = 0, g_failed = 0;
#define CHECK(cond) do { ++g_checks; if (!(cond)) { ++g_failed; \
    std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  " #cond "\n"; } } while (0)
#define CHECK_THROWS_OOR(expr) do { ++g_checks; bool t = false; \
    try { expr; } catch (const std::out_of_range&) { t = true; } \
    if (!t) { ++g_failed; std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ \
    << "  expected out_of_range: " #expr "\n"; } } while (0)

template <typename T>
bool equals(const ForwardList<T>& l, std::initializer_list<T> expected) {
    if (l.size() != expected.size()) return false;
    std::size_t i = 0;
    for (const T& e : expected) if (!(l[i++] == e)) return false;
    return true;
}


struct Tracked {
    static int live;
    static int copies_until_throw;  
    int v;
    explicit Tracked(int x) : v(x) { ++live; }
    Tracked(const Tracked& o) : v(o.v) {
        if (copies_until_throw == 0) throw std::runtime_error("copy failed");
        if (copies_until_throw > 0) --copies_until_throw;
        ++live;
    }
    ~Tracked() { --live; }
    bool operator==(const Tracked& o) const { return v == o.v; }
};
int Tracked::live = 0;
int Tracked::copies_until_throw = -1;

struct NoDefault {  
    int a; std::string s;
    NoDefault(int x, std::string y) : a(x), s(std::move(y)) {}
    bool operator==(const NoDefault& o) const { return a == o.a && s == o.s; }
};

void test_basic() {
    ForwardList<int> l;
    CHECK(l.empty()); CHECK(l.size() == 0);
    l.push_front(10); l.push_front(20); l.push_front(30);
    l.pop_front();
    CHECK(equals(l, {20, 10}));
    CHECK(l.front() == 20);
    l.front() = 7;
    CHECK(l[0] == 7);
    CHECK_THROWS_OOR(ForwardList<int>().front());
    CHECK_THROWS_OOR(ForwardList<int>().pop_front());
}

void test_single() {
    ForwardList<int> l{42};
    CHECK(l.size() == 1 && l[0] == 42);
    l.reverse(); CHECK(equals(l, {42}));
    l.erase(0); CHECK(l.empty());
}

void test_insert_erase() {
    ForwardList<int> l{10, 20, 30};
    l.insert(1, 15); CHECK(equals(l, {10, 15, 20, 30}));
    l.insert(0, 1);  CHECK(equals(l, {1, 10, 15, 20, 30}));
    l.insert(l.size(), 99); CHECK(equals(l, {1, 10, 15, 20, 30, 99}));
    l.erase(0); CHECK(equals(l, {10, 15, 20, 30, 99}));
    l.erase(l.size() - 1); CHECK(equals(l, {10, 15, 20, 30}));
    l.erase(1); CHECK(equals(l, {10, 20, 30}));
    CHECK_THROWS_OOR(l.insert(4, 0));
    CHECK_THROWS_OOR(l.erase(3));
    CHECK_THROWS_OOR(l.erase(100));
    CHECK(equals(l, {10, 20, 30}));  
    ForwardList<int> e;
    e.insert(0, 5); CHECK(equals(e, {5}));
    CHECK_THROWS_OOR(ForwardList<int>().erase(0));
}

void test_index() {
    ForwardList<int> l{1, 2, 3};
    l[1] = 20; CHECK(equals(l, {1, 20, 3}));
    const ForwardList<int>& c = l;
    CHECK(c[2] == 3);
    CHECK_THROWS_OOR(l[3]);
    CHECK_THROWS_OOR(c[3]);
    CHECK_THROWS_OOR(ForwardList<int>()[0]);
}

void test_remove() {
    ForwardList<int> l{1, 2, 2, 2, 3, 2};
    l.remove(2); CHECK(equals(l, {1, 3}));
    l.remove(42); CHECK(equals(l, {1, 3}));
    ForwardList<int> all{5, 5, 5};
    all.remove(5); CHECK(all.empty());
    ForwardList<int> e; e.remove(1); CHECK(e.empty());
    ForwardList<int> alias{4, 4, 1};
    alias.remove(alias[0]);  
    CHECK(equals(alias, {1}));
}

void test_reverse() {
    ForwardList<int> e; e.reverse(); CHECK(e.empty());
    ForwardList<int> l{1, 2, 3, 4};
    l.reverse(); CHECK(equals(l, {4, 3, 2, 1}));
    int* before = &l[0];
    l.reverse();
    CHECK(&l[3] == before);  
}

void test_copy_move() {
    ForwardList<int> a{10, 20, 30};
    ForwardList<int> b = a;
    b.push_front(5); b[1] = 11;
    CHECK(equals(a, {10, 20, 30}));
    CHECK(equals(b, {5, 11, 20, 30}));
    ForwardList<int> c = std::move(a);
    CHECK(a.empty() && a.size() == 0);
    CHECK(equals(c, {10, 20, 30}));
    a.push_front(1); CHECK(equals(a, {1}));  

    ForwardList<int> e1, e2 = e1, e3 = std::move(e1);
    CHECK(e2.empty() && e3.empty());

    ForwardList<int> d{9, 9};
    d = c; CHECK(equals(d, {10, 20, 30}));
    d = ForwardList<int>{7}; CHECK(equals(d, {7}));
    ForwardList<int> f{1, 2};
    f = std::move(d); CHECK(equals(f, {7}) && d.empty());

    ForwardList<int>& fr = f;
    f = fr;             CHECK(equals(f, {7}));   
    f = std::move(fr);  CHECK(equals(f, {7}));   
}

void test_types() {
    ForwardList<NoDefault> nd;
    nd.emplace_front(1, "a");
    nd.emplace_front(2, "b");
    nd.insert(1, NoDefault(3, "c"));
    CHECK(nd.size() == 3 && nd[1].s == "c");
    nd.erase(1);
    CHECK(nd[0].a == 2 && nd[1].a == 1);

    ForwardList<std::unique_ptr<int>> mo; 
    mo.push_front(std::make_unique<int>(1));
    mo.emplace_front(new int(2));
    mo.insert(1, std::make_unique<int>(3));
    CHECK(*mo[0] == 2 && *mo[1] == 3 && *mo[2] == 1);
    mo.reverse();
    ForwardList<std::unique_ptr<int>> moved = std::move(mo);
    CHECK(moved.size() == 3 && mo.empty());
    moved.pop_front(); moved.erase(0);
    CHECK(moved.size() == 1);

    ForwardList<std::string> s{"x", "y"};
    CHECK(s.emplace_front(3, 'z') == "zzz");
}

void test_exceptions_and_leaks() {
    {
        ForwardList<Tracked> l;
        for (int i = 0; i < 5; ++i) l.emplace_front(i);
        CHECK(Tracked::live == 5);
        Tracked::copies_until_throw = 3;  
        bool threw = false;
        try { ForwardList<Tracked> copy = l; } catch (const std::runtime_error&) { threw = true; }
        Tracked::copies_until_throw = -1;
        CHECK(threw);
        CHECK(Tracked::live == 5);  

        ForwardList<Tracked> target;
        target.emplace_front(100);
        Tracked::copies_until_throw = 2;
        threw = false;
        try { target = l; } catch (const std::runtime_error&) { threw = true; }
        Tracked::copies_until_throw = -1;
        CHECK(threw);
        CHECK(target.size() == 1 && target[0].v == 100);  

        Tracked probe(1);
        Tracked::copies_until_throw = 0;
        threw = false;
        try { l.push_front(probe); } catch (const std::runtime_error&) { threw = true; }
        Tracked::copies_until_throw = -1;
        CHECK(threw && l.size() == 5);
        l.clear();
        CHECK(Tracked::live == 2);  
    }
    CHECK(Tracked::live == 0);
}

void test_large() {
    ForwardList<int> big;
    for (int i = 0; i < 1000000; ++i) big.push_front(i);
    CHECK(big.size() == 1000000);
    big.clear(); 
    CHECK(big.empty());
}

int main() {
    test_basic(); test_single(); test_insert_erase(); test_index();
    test_remove(); test_reverse(); test_copy_move(); test_types();
    test_exceptions_and_leaks(); test_large();
    std::cout << (g_checks - g_failed) << "/" << g_checks << " checks passed\n";
    return g_failed ? 1 : 0;
}