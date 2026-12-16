//
// Created by dayu on 2026/12/15.
//
#include <iostream>
#include <string>
using namespace std;

class Figure {
public:
    virtual string getName() const = 0;
    virtual double getArea() const = 0;
};

void display(Figure & fig) {
    cout << fig.getName()
         << "的面积是:"
         << fig.getArea() << endl ;
}

class Circle
: public Figure
{
public:
    Circle(double r)
    : _radius(r)
    {}

    string getName() const override
    {
        return "Circle";
    }
    double getArea() const override
    {
        return PI * _radius * _radius;
    }
private:
    static  constexpr double PI = 3.14; // constexpr 浮点型负责，编译时无法确定，运行时才能确定，double就是运行时常量，用constexpr改称编译时常量
    double _radius;
};

class Rectangle
    : public Figure {
public:
    Rectangle(double len,double wid)
    :_length(len)
    ,_width(wid)
    {}

    string getName() const override {
        return "Rectangle";
    }

    double getArea() const override {
        return _length*_width;
    }

private:
    double _length;
    double _width;
};

void test0() {
    Rectangle rec(23,30);
    display(rec);
    Circle circle(1);
    display(circle);
}

int main () {
    test0();
}