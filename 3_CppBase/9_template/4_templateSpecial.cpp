//
// Created by dayu on 2026/12/21.
//
#include <cstring>
#include <iostream>
using namespace std;

template <class T>
T add(T x, T y) {
    return x + y;
}

// 特化模板，告诉编译器这里是一个模板
// 指明针对什么类型进行的特化
template<>
const char * add<const char *>(const char * a1, const char * a2) {
    // 先开空间
    char * ptmp = new char[strlen(a1) + strlen(a2) + 1]();
    strcpy(ptmp, a1);
    strcat(ptmp, a2);
    return ptmp;
}

void test0() {
    int a1 = 2;
    int a2 = 3;
    double b1 = 4.0;
    double b2 = 5.1;
    string s1 = "Hello";
    string s2 = ",World";

    cout << add(a1, a2) << endl;
    cout << add(b1, b2) << endl;
    cout << add(s1, s2) << endl;

    const char * pstr = "Hello";
    const char * pstr2 = ",World";
    // cout << add(pstr, pstr2) << endl;
    cout << add<string>(pstr, pstr2) << endl;

    const char * res = add(pstr, pstr2);
    cout << res << endl;
    delete[] res;

    cout << add<const char*>(pstr, pstr2) << endl;
}
int main() {
    test0();
    return 0;
}