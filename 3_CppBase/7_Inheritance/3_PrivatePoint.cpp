//
// Created by dayu on 2026/11/6.
//
#include <iostream>
using namespace std;

class Point {
public:
    Point(int x, int y) : _ix(x), _iy(y) {
        cout << "Point(int,int)" << endl;
    }
    ~Point() {
        cout << "~Point()" << endl;
    }

    void print() {
        cout << "(" << _ix << " " << _iy << ")" << endl;
    }

protected:
    int _ix;

private:
    int _iy;
};

class Point3D : private Point {
public:
    Point3D(int x, int y, int z)
    : Point(x, y) // 显示调用基类，初始化基类子对象
    , _iz(z) {
        cout << "Point3D(int x, int y, int z)" << endl;
    }

    void display() {
        // 通过基类子对象访问_ix
        cout << _ix << endl;
        // print在Point3D这一层成为了protected属性
        // cout << _iy << endl;
        print();
        cout << "," << _iz << ")" << endl;
    }

    ~Point3D() {
        cout << "~Point3D()" << endl;
    }
private:
    int _iz;
};

class Point4D : public Point3D {
    void func() {
        // print();
    }
};

void test0() {
    // 从内存的角度上
    // 创建一个派生类对象，其内存布局中
    // 会存在一个完整的基类对象（基类子对象）
    cout << sizeof(Point3D) << endl;
    Point3D pt3d1(1, 2, 3);
    pt3d1.display();
    // pt3d1.print(); // 基类共有成员函数  error
}

int main() {
    test0();
    return 0;
}