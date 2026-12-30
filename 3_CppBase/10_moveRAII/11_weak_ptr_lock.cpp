//
// Created by dayu on 2026/12/30.
//
#include <iostream>
#include <memory>
using namespace std;

void test0() {
    shared_ptr<int> sp(new int(10));
    weak_ptr<int> wp; // 无参构造，没有管理
    wp = sp;
    weak_ptr<int> wp2(sp);
    weak_ptr<int> wp3(wp);

    shared_ptr<int> sp2 = wp.lock();

    if (sp2) {
        cout << "true" << endl;
        cout << *sp2 << endl;
    }
    cout << sp2.use_count() << endl; // 2
    // *wp;  只是创建一个，管理的还是wp


    if (!wp.expired()) {
        cout << "true" << endl;
    }
}

int main () {
    test0();
    return 0;
}