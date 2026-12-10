//
// Created by dayu on 2026/12/8.
//
#include <iostream>
using namespace std;
class A
{
public:
    void print() const{
        cout << "A::print()" << endl;
    }
    double _a;
};

class B
: virtual public A
{
public:
    double _b;
};

class C
: virtual public A
{
public:
    double _c;
};

class D
: public B
, public C
{
public:
    double _d;
};

void test0() {
    cout << sizeof(A) << endl; // 8   1个double
    cout << sizeof(B) << endl; // 24  2个double + 1ge_vbptr
    cout << sizeof(C) << endl; // 24  2个double + 1ge_vbptr
    cout << sizeof(D) << endl; // 48  4个double  + 2个_vbptr
    D d1;
    d1.print(); // 虚继承解决   A::print()
}

int main() {
    test0();
}