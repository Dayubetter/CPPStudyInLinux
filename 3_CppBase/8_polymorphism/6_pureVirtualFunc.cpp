//
// Created by dayu on 2026/12/14.
//
#include <iostream>
using namespace std;

class A {
public:
    // 声明纯虚函数
    virtual void print() const = 0;
    virtual void display() const = 0;
};

class B
    : public A
{
public:
    void print() const override {
        cout << "B:print()" << endl;
    }

    void display() const override {
        cout << "B:display()" << endl;
    }

};

class C
    : public A
{
public:
    void print() const override {
        cout << "C:print()" << endl;
    }
};

class D
    :public C
{
public:
    void display() const override {
        cout << "D:display()" << endl;
    }
};

void test0() {
    B b;
    A * pa = &b;
    pa->print();

    /*C c;
    pa = &c;
    pa->print();*/

    A & ref = b;
    ref.print();
    /*A & ref2 = c;
    ref2.print();*/

    D d;
    pa = &d;
    pa->print();
    pa->display();
}

int main() {
    test0();
    return 0;
}