//
// Created by dayu on 2026/12/21.
//
#include <cstring>
#include <iostream>
using namespace std;

// kBase和T都是模板参数 T是类型参数，实例化成具体的类型，kBase 是非类型参数，实例化成一个具体的int型数据
//
// 必须是整形，浮点型是运行时确定具体内容，而模板时编译时的！！！
template <class T ,int kBase>
T add(T x, T y) {
    return x + y + kBase;
}

template <class T>
T add(T x, T y,int kBase) {
    return x + y + kBase;
}


void test0() {
    int a1 = 2;
    int a2 = 3;
    double b1 = 4.0;
    double b2 = 5.1;

    cout << add (1.3,1.3,10) << endl;
    cout << add<int,3>(a1, a2) << endl;
    cout << add<double,2>(b1, b2) << endl;


}
int main() {
    test0();
    return 0;
}