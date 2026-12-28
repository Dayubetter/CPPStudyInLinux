//
// Created by dayu on 2026/12/28.
//
#include <iostream>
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


template <class T>
class RAII
{
public:
    //1.在构造函数中初始化资源（托管资源）
    RAII(T * data)
    : _data(data)
    {
        cout << "RAII(T*)" << endl;
    }

    //2.在析构函数中释放资源
    ~RAII(){
        cout << "~RAII()" << endl;
        if(_data){
            delete _data;
            _data = nullptr;
        }
    }

    //3.提供若干访问资源的方法
    T * operator->(){
        return _data;
    }

    T & operator*(){
        return *_data;
    }

    T * get() const{
        return _data;
    }

    void reset(T * data){
        if(_data){
            delete _data;
            _data = nullptr;
        }
        _data = data;
    }

    //4.不允许复制或赋值
    RAII(const RAII & rhs) = delete;
    RAII& operator=(const RAII & rhs) = delete;
private:
    T * _data;
};

void test0() {
    RAII<Point> ra(new Point(10, 20));
    ra->print();
    (*ra).print();

    ra.reset(new Point(100, 200));
    ra->print();

    RAII<int> ra2(new int(10));
    cout << *ra2 << endl;
    cout << ra2.get() << endl;

    ra2.reset(new int(20));
    cout << *ra2 << endl;
    cout << ra2.get() << endl;
}
int main() {
    test0();
    return 0;
}