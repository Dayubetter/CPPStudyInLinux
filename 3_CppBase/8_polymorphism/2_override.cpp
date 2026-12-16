//
// Created by dayu on 2026/12/13.
//
#include <iostream>
using namespace std;

class Base{
public:
    Base(long x)
    : _base(x)
    {}

    virtual void display() const{
        cout << "Base::display()" << endl;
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
    {}

    // 基类是虚函数，派生类中如果满足条件，自动的也是虚函数
    void display() const override{
        cout << "Derived::display()" << endl;
    }
private:
    long _derived;
};

void print(Base * pbase){
    pbase->display();
}

void test0(){
    Base base(10);
    Derived dd(1,2);

    print(&base);
    cout << endl;
    //用一个基类指针指向派生类对象
    //能够操纵的只有基类部分
    // 加了一个virtual以后，多了一个虚函数指针，内存从8  16  变成了 16  24
    print(&dd);

    cout << "sizeof(Base):" << sizeof(Base) << endl;
    cout << "sizeof(Derived):" << sizeof(Derived) << endl;
}

int main() {
    test0();
    return 0;
}