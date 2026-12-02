//
// Created by dayu on 2026/12/2.
//
#include <iostream>
using namespace std;

class Base {
public:
    Base(long x)
        :_base(x)
    { cout << "Base()" << endl; }
    ~Base() { cout << "~Base()" << endl; }

    long _data = 10;
private:
    long _base;
};

class Derived
: public Base
{
public:
    // derived的构造函数中需要完成基类子对象的初始化
    // 需要手动调用基类的构造参数
    // 如果没有手动调用基类的构造函数，编译器会自动调用基类构造函数
    // 或者所有参数都有默认值的有参构造来完成基类子对象的初始化
    Derived(long base,long derived)
    :Base(base) // 基类子对象的初始化写的是基类的类名
    , _derived(derived)
    { cout << "Derived(long)" << endl; }

    ~Derived() { cout << "~Derived()" << endl; }

    void print() {
        cout << _data << endl;
    }

    long _data = 20;
private:
    long _derived;
};

void test() {
    Derived d(1,1);
    d.print();
    cout << d._data << endl;
    cout << d.Base::_data << endl; // 不推荐使用
    cout << sizeof(Base) << endl;  // 16
    cout << sizeof(Derived) << endl;  // 32
}

int main() {

    test();
    return 0;
}