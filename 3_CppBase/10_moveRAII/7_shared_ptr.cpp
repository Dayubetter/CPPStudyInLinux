//
// Created by dayu on 2026/12/29.
//
#include <iostream>
#include <memory>
#include <vector>
using namespace std;

void test0() {
    shared_ptr<int> sp(new int(10));
    shared_ptr<int> sp2(sp);

    cout << *sp << endl;
    cout << *sp2 << endl;
    cout << sp.get() << endl;
    cout << sp2.get() << endl;

    cout << sp.use_count() << endl;
    cout << sp2.use_count() << endl;

    cout << endl;
    shared_ptr<int> sp3(new int(10));
    sp = sp3;
    cout << sp.use_count() << endl; // 2
    cout << sp2.use_count() << endl; // 1
    cout << sp3.use_count() << endl; // 2

    cout << endl;
    vector<shared_ptr<int>> vec;
    vec.push_back(sp);
    vec.push_back(move(sp2));
    cout << sp.use_count() << endl; // 3
    cout << sp2.use_count() << endl; // 0 移交了管理权
}

int main() {
    test0();
    return 0;
}