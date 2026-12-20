//
// Created by dayu on 2026/12/20.
//
#include <iostream>
using namespace std;

//函数模板的声明
template <class T>
T add(T t1, T t2);


void test1(){
    int i1 = 1, i2 = 2;
    cout << add(i1,i2) << endl;
}

//函数模板的实现 放下面就没问题，但是分开头文件就不行
template <class T>
T add(T t1, T t2)
{
    return t1 + t2;
}

int main() {
    test1();
}