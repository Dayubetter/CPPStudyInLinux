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
private:
    long _base;
};

class Test {
public:
    Test(long x)
        :_test(x)
    { cout << "Test()" << endl; }
    ~Test() { cout << "~Test()" << endl; }
private:
    long _test;
};



class Derived
: public Base
{
public:
    // derived的构造函数中需要完成基类子对象的初始化
    // 需要手动调用基类的构造参数
    // 如果没有手动调用基类的构造函数，编译器会自动调用基类构造函数
    // 或者所有参数都有默认值的有参构造来完成基类子对象的初始化
    Derived(long base,long derived,long test)
    :Base(base) // 基类子对象的初始化写的是基类的类名
    // : Base()  //自动调用Base的无参构造
    , _derived(derived)
    ,_t1(test) // 成员子对象的初始化写的是成员名字
    ,_b1(base)
    { cout << "Derived(long)" << endl; }

    ~Derived() { cout << "~Derived()" << endl; }

private:
    long _derived;
    Test _t1;
    Base _b1; // 基类类型的成员子对象
};

void test() {
    Derived d(1,1,1);
}

int main() {
    /*
        Base()
        Derived(long)
        ~Derived()
        ~Base()
     */
    test();
    return 0;
}