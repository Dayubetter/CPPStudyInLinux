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
    void show() const{
        cout << "B::show()" << endl;
    }
};

class C
{
public:
    C(){cout << "C()" << endl; }
    ~C(){ cout << "~C()" << endl; }
    void display() const{
        cout << "C::display()" << endl;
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
    //void print() const{
    //    cout << "D::print()" << endl;
    //}
};

void test0() {
    D d1;
    d1.print();
    d1.show();
    d1.display();
}

int main() {
    test0();
}