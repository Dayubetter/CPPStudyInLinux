//
// Created by dayu on 2026/12/23.
//
#include <iostream>
using namespace std;

template <class T,int kCapacity = 10>
class Stack {
public:
    Stack()
        :_top(-1)
        ,_data(new T [kCapacity]())
    {}

    ~Stack() {
        if (_data) {
            delete [] _data;
            _data = nullptr;
        }
    }

    bool empty() {
        return _top == -1;
    }

    bool full() {
        return _top == kCapacity - 1;
    }

    void push(T &t) {
        if (!full()) {
            _data[++_top] = t;
        }
    }

    void pop() {
        if (!empty()) {
            --_top;
        }
    }

    T top();

private:
    int _top;
    T * _data;
};

// 类模板的成员函数如果在类定义之外实现
// 不仅要写出模板声明，还需要类作用域限定的地方写出类的完整名
template <class T,int kCapacity>
T Stack<T,kCapacity>::top() {
    if (!empty()) {
        return _data[_top];
    }
}

void test0() {
    Stack<int> s1;
    Stack<double,20> s2;
}

int main() {
    test0();
    return 0;
}