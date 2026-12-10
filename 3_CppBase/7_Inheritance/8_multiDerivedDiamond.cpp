//
// Created by dayu on 2026/12/8.
//
#include <iostream>
using namespace std;

class A
{
public:
    void print() const{
        cout << "A::print()" << _a << endl;
    }
    double _a;
};

class B
: public A
{
public:
    double _b;
};

class C
: public A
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
    cout << sizeof(D) << endl; // 40  5个double
    D d1;
    // d1.print(); // 虚继承解决
}

int main() {
    test0();
}