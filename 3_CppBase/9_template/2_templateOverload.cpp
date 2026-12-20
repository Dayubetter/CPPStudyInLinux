//
// Created by dayu on 2026/12/20.
//
#include <iostream>
using namespace std;

// 在同一个源文件中尽量避免多个通用模板之间进行重载
/*template <class T>
T add(T t1,T t2) {
    cout << "mode1" << endl;
    return t1 + t2;
}*/

template <class T1,class T2>
T1 add(T1 t1,T2 t2) {
    cout << "mode2" << endl;
    return t1 + t2;
}

void test0(){
    short s1 = 1, s2 = 2;
    int i1 = 3, i2 = 4;
    long l1 = 5, l2 = 6;
    double d1 = 1.1, d2 = 2.2;

    // 在具体的调用时根据传入的参数推导出T的类型应该实例化为short
    // 模板函数推导的方式称之为隐式实例化
    cout << "add(s1,s2): " << add(s1,s2) << endl;
    cout << "add(i1,i2): " << add(i1,i2) << endl;
    cout << "add(l1,l2): " << add(l1,l2) << endl;

    // 指定了T此时应该实例化为int，此时制定了类型参数，就不会根据传入的参数的实际类型推导
    // 显示实例化
    cout << "add(d1,d2): " << add<int>(d1,d2) << endl;
}

void test1() {
    int num = 2;
    double num2 = 2.2;
    // cout << add(num, num2) << endl; // 没有重载error
    cout << add(num, num2) << endl;
    cout << add(num2, num) << endl;

    cout << endl;
    cout << add<int,double>(num, num2) << endl;

    cout << endl;
    // 参数类型转换相同，选择参数使用较少的模板
    cout << add<double>(num, num2) << endl;
    // 匹配mode2不需要让参数进行任何的类型转换
    // 如果匹配mode1,需要第二个参数进行类型转换，所以编译器会选择更匹配的模板
    cout << add<int>(num, num2) << endl;
}

int main() {
    test1();
    return 0;
}