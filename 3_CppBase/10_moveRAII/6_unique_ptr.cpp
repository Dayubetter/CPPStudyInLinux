//
// Created by dayu on 2026/12/29.
//
#include <iostream>
#include <memory>
#include <vector>
using namespace std;

class Point {
public:
    Point(int x, int y)
        :_ix(x)
        ,_iy(y)
    {
    }

    void print() const {
        cout << "(" << _ix << "," << _iy << ")"<< endl;
    }
private:
    int _ix;
    int _iy;
};

void test0() {
    unique_ptr<int> p1(new int(10));
    cout << *p1 << endl;
    cout << p1.get() << endl;

    unique_ptr<Point> up2(new Point(5, 6));
    (*up2).print();
    cout << up2.get() << endl;

    unique_ptr<Point> up3(new Point(7, 8));
    // 拷贝构造已经被删除
    // unique_ptr<Point> up4 = up3;
    // 赋值运算符函数也被删除
    // up3 = up2;

    vector<unique_ptr<Point>> vec;
    // vec.push_back(up2); // error push_back参数需要一个有值属性的unique_ptr
    // vector的元素时利用unique_ptr的移动构造
    vec.push_back(unique_ptr<Point>(new Point(9, 10)));
    vec[0]->print();
    vec.push_back(move(up2));
    vec[1]->print();

    // up2->print(); // 段错误 up2移交了管理权
}

int main() {
    test0();
    return 0;
}