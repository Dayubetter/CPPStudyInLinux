//
// Created by dayu on 2026/12/29.
//

#include <iostream>
#include <memory>
using namespace std;

class Child;

class Parent
{
public:
    Parent()
    { cout << "Parent()" << endl; }
    ~Parent()
    { cout << "~Parent()" << endl; }
    //只需要Child类型的指针，不需要类的完整定义
    // 修改weak_ptr
    weak_ptr<Child> _wpChild;
};

class Child
{
public:
    Child()
    { cout << "child()" << endl; }
    ~Child()
    { cout << "~child()" << endl; }
    shared_ptr<Parent> _spParent;
};

void test0() {
    shared_ptr<Parent> parentPtr(new Parent());
    shared_ptr<Child> childPtr(new Child());

    cout << parentPtr.use_count() << endl; // 1
    cout << childPtr.use_count() << endl; // 1

    cout << endl;
    parentPtr->_wpChild = childPtr;
    childPtr->_spParent = parentPtr;
    cout << parentPtr.use_count() << endl;  // 2
    cout << childPtr.use_count() << endl;   // 1
}

int main() {
    test0();
    return 0;
}