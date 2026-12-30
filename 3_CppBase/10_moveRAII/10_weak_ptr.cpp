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
    cout << sp.use_count() << endl; // 1
    cout << wp.use_count() << endl; // 1 weak 的use_count返回的管理的shared的引用计数
    cout << wp2.use_count() << endl; // 1
    cout << wp3.use_count() << endl; // 1

    if (sp) {
        cout << *sp << endl;
    }
}

int main () {
    test0();
    return 0;
}