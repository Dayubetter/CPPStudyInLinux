//
// Created by dayu on 2026/12/15.
//
#include <iostream>
using namespace std;
class Base {
protected:
    Base(int base)
    : _base(base)
    {
        cout << "Base()" << endl;
    }

    int _base;
};
class Derived
: public Base
{
public:
    Derived(int base, int derived)
    : Base(base)
    , _derived(derived)
    // , _b1(base) // error,Base对象不能作为Derived的成员子对象 protect只能在本类和派生类中访问
    { cout << "Derived(int,int)" << endl; }

    void print() const
    {
        cout << "_base:" << _base
        << ", _derived:" << _derived << endl;
    }
private:
    int _derived;
    // Base _b1;
};

void test0()
{
    // Base base(1);//error
    Derived derived(1, 2);
    Base* base = &derived;
}

int main() {
    test0();
    return 0;
}