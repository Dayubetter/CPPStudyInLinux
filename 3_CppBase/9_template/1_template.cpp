//
// Created by dayu on 2026/12/18.
//

#include <iostream>
using namespace std;

// 编译阶段，在使用函数模板时，会根据传入的参数，去实例化出相应的模板参数
#if 0
int add(int a, int b) {
    return a + b;
}

double add(double a, double b) {
    return a + b;
}
#endif


// T成为模板参数，此时也是类型参数，可以实例化成各种类型
template <class T>
T add(T a, T b) {
    return a + b;
}



void test0() {
    int a1= 2;
    int a2= 3;
    double b1= 4.1;
    double b2= 5.2;
    string s1= "hello";
    string s2= ",world";
    cout << add(a1, a2) << endl;
    cout << add(b1, b2) << endl;
    cout << add(s1, s2) << endl;
}

void test1() {
    int i1= 2;
    int i2= 9;
    cout << add<int>(i1, i2) << endl; // 显示实例化
}

int main() {
    test1();
    return 0;
}