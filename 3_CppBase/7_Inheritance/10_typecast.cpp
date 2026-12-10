//
// Created by dayu on 2026/12/9.
//
#include <iostream>
using namespace std;

class Base {
public:
    Base(long base)
    : _base(base)
    { cout << "Base()" << endl; }

    virtual void display(){
        cout << "Base::display()" << endl;
    }

    ~Base()
    {
        cout << "~Base()" << endl;
    }
    long _base = 10;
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

    void print() const {
        cout << "Derived::print()" << _derived << endl;
    }

    long _derived;
};

void test0() {
    Base base(10);
    Derived d1(10,20);

    // 会调用Base类的赋值运算符函数
    // Base & operator=(const Base & rhs);
    // base.operator=(d1);
    // 形参初始化的过程const Base & rhs =d1;
    base = d1;  //ok
    // d1 = base; // error

    // 和上类似，由派生类向基类转换 向上转换
    Base * pbase = &d1;   // 实际指向Derived的base部分
    pbase->display();
    // pbase->print();
    // Derived * pderiv = &base; // error Derived类的指针指向Base对象，除了操纵Base对象的空间，还需要操纵一片空间，只能是非法空间，所以会报错。

    Base & rbase = d1; // ok
    // Derived & rderiv = base; // error 直接向下转换都是不行的
}

void test1() {
    Base base(10);
    Derived d1(10,20);

    // C语言转换不管是否合理都会有一个派生类指针
    // 合理向下转换
    Base * pbase = &d1;
    Derived * pderiv = (Derived*)pbase;  // 本身有一个derived合法空间
    pderiv->print();

    // 不合理向下转换
    Base * pbase2 = &base;
    Derived * pderiv2 = (Derived*)pbase2;  // 有包含一个非法空间
    pderiv2->print();

}

void test2() {
    Base base(10);
    Derived d1(10,20);

    // 使用dynamic_cast需要有多态的内容
    // Base * pbase = &d1;
    // Derived * pderiv = dynamic_cast<Derived *>(pbase); // 合理转换
    // pderiv->print();

    Base * pbase2 = &base;
    Derived * pderiv2 = dynamic_cast<Derived *>(pbase2); // 不合理转换 得到是一个Derived * 类型的空指针
    if (pderiv2 != nullptr) {
        pderiv2->print();
    }else {
        cout << "pderiv2 is null" << endl;
    }

}

int main () {
    test2();
}