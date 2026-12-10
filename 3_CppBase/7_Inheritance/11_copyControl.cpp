//
// Created by dayu on 2026/12/9.
//
#include <iostream>
using namespace std;

class Base {
public:
    Base(long base = 10)
    : _base(base)
    { cout << "Base()" << endl; }

    virtual void display(){
        cout << "Base::display()" << endl;
    }

    void print() const {
        cout << "Base::print()" << _base << endl;
    }

    ~Base()
    {
        cout << "~Base()" << endl;
    }
private:
    long _base;
};

class Derived
: public Base
{
public:
    Derived(long base,long derived)
    : Base(base)
    , _derived(derived)
    {
        cout << "Derived(long)" << endl;
    }

    ~Derived(){
        cout << "~Derived()" << endl;
    }

    // 显示写出拷贝构造
    Derived(const Derived &rhs)
        :Base(rhs) // 显示调用基类拷贝构造
        ,_derived(rhs._derived)
    {
        cout << "Derived(const Derived &)" << endl;
    }
    // 显示写出赋值运算符函数
    Derived &operator=(const Derived &rhs) {
        cout << "Derived赋值运算符函数" << endl;
        Base::operator=(rhs); // 显示调用基类赋值运算符函数
        _derived = rhs._derived;
        return *this;
    }

    void print() const {
        Base::print();
        cout << "Derived::print()" << _derived << endl;
    }
private:
    long _derived;
};


void test0() {
    Derived d1(1,2);
    Derived d2 =d1;
    d2.print();

    Derived d3(3,4);
    d1 = d3;
    d1.print();
}

int main() {
    test0();
}