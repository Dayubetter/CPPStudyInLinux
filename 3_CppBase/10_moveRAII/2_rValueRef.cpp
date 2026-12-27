//
// Created by dayu on 2026/12/27.
//
#include <iostream>
using namespace std;

void test0() {
    int a = 10;
    cout << &a << endl;
    int && ref =std::move(a);
    cout << &a << endl;
    cout << &ref << endl;

    ref = 100; // 通过右值引用进行操作，本体也发生改变
    cout << a << endl;

    // 0x7ffe5affb13c
    // 0x7ffe5affb13c
    // 0x7ffe5affb13c

}

int main() {
    test0();
    return 0;
}