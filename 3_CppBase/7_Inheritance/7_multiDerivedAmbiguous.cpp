//
// Created by dayu on 2026/12/8.
//
#include <iostream>
using namespace std;


class A
{
public:
    A(){ cout << "A()" << endl; }
    ~A(){ cout << "~A()" << endl; }
    void print() const{
        cout << "A::print()" << endl;
    }
};

class B
{
public:
    B(){ cout << "B()" << endl; }
    ~B(){ cout << "~B()" << endl; }
    void print() const{
        cout << "B::print()" << endl;
    }
};

class C
{
public:
    C(){cout << "C()" << endl; }
    ~C(){ cout << "~C()" << endl; }
    void print() const{
        cout << "C::print()" << endl;
    }
};

class D
// : public A,B,C  // 如果这样定义，那么D类公有继承了A类，但是对B/C类采用的默认的继承方式是private
    :public A
    ,public B
    ,public C
{
public:
    D(){ cout << "D()" << endl; }
    ~D(){ cout << "~D()" << endl; }
    void print() const{
        cout << "D::print()" << endl;
    }
};

void test0() {
    D d1;
    // 三个基类都定义了print函数，而派生类没有定义，编译器不知道通过哪个基类子对象调用print
    d1.A::print();
    d1.B::print();
    d1.C::print();  // 不推荐用，不符合面向对象
    d1.print();
}

int main() {
    test0();
}