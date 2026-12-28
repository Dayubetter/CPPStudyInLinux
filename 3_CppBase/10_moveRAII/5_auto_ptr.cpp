//
// Created by dayu on 2026/12/28.
//
#include <iostream>
#include <memory>
using namespace std;

void test0() {
    int *p = new int(20);
    auto_ptr<int> ap(p);
    cout << p << endl;
    cout << ap.get() << endl;
    cout << *ap << endl;

    // 为什么弃用
    auto_ptr<int> ap2 = ap;
    cout << ap2.get() << endl;
    cout << *ap2 << endl;

    cout << *ap << endl; // 段错误，auto_ptr提供了拷贝构造，但是底层是类似移动构造移交管理权的方法，ap底层的指针实际已经置空了

    /*
    template <class _Tp>
    class auto_ptr {
    public:
        //拷贝构造
       auto_ptr(auto_ptr& __a) __STL_NOTHROW          **又区别于拷贝构造**
       //ap2的_M_ptr 被赋值为 ap调用release函数的返回值
       : _M_ptr(__a.release())
       {}

        //ap调用release函数
       _Tp* release() __STL_NOTHROW
       {
         //用局部的指针__tmp接管ap的指针所指向的资源
        _Tp* __tmp = _M_ptr;
        _M_ptr = nullptr; //将ap底层的指针设为空指针
        return __tmp;//返回的就是原本ap管理的资源的地址
      }

    private:
      _Tp* _M_ptr;
    };
    */
}

int main() {
    test0();
    return 0;
}