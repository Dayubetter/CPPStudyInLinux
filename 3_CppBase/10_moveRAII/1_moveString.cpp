//
// Created by dayu on 2026/12/27.
//
#include <string.h>
#include <iostream>

using std::cout;
using std::endl;


class String
{
public:
    String()
    /* : _pstr(nullptr) */
    : _pstr(new char[1]())
    {
        cout << "String()" << endl;
    }

    String(const char *pstr)
    : _pstr(new char[strlen(pstr) + 1]())
    {
        cout << "String(const char *)" << endl;
        strcpy(_pstr, pstr);
    }

    // 拷贝构造
    String(const String & rhs)
    : _pstr(new char[strlen(rhs._pstr) + 1]())
    {
        cout << "String(const String &)" << endl;
        strcpy(_pstr, rhs._pstr);
    }

    // 移动构造
    String(String && rhs)
    : _pstr(rhs._pstr)
    {
        cout << "String(String&&)" << endl;
        rhs._pstr = nullptr;
    }

    // 赋值函数
    String & operator=(const String & rhs)
    {
        cout << "String &operator=(const String &)" << endl;
        if(this != &rhs)
        {
            delete [] _pstr;
            _pstr = new char[strlen(rhs._pstr) + 1]();
            strcpy(_pstr, rhs._pstr);
        }
        return *this;
    }

    // 移动赋值
    String & operator=(String && rhs){
        if(this != &rhs){
            delete [] _pstr;
            //浅拷贝
            _pstr = rhs._pstr;
            rhs._pstr = nullptr;
            cout << "String& operator=(String&&)" << endl;
        }
        return *this;
    }

    size_t length() const
    {
        size_t len = 0;
        if(_pstr)
        {
            len = strlen(_pstr);
        }

        return len;

    }

    const char * c_str() const
    {
        if(_pstr)
        {
            return _pstr;
        }
        else
        {
            return nullptr;
        }
    }


    ~String()
    {
        cout << "~String()" << endl;
        if(_pstr)
        {
            delete [] _pstr;
            _pstr = nullptr;
        }
    }

    void print() const
    {
        if(_pstr)
        {
            cout << "_pstr = " << _pstr << endl;
        }else{
            cout << endl;
        }
    }

private:
    char * _pstr;
};

void test0(){
    String s1("hello");
    //拷贝构造
    String s2 = s1;
    //先构造，再拷贝构造
    //利用"hello"这个字符串创建了一个临时对象
    //并复制给了s3
    //这一步实际上new了两次
    String s3 = "hello";

    /*String(const char *)
    String(const String &)
    String(const char *)
    String(const String &)
    ~String()
    ~String()
    ~String()
    ~String()*/

    /*String(const char *)
    String(const String &)
    String(const char *)
    String(String&&)
    ~String()
    ~String()
    ~String()
    ~String()*/

}

void test1() {
    String s3("hello");
    s3 = String("aaaaaaa"); // 右值调用移动赋值

    /*String(const char *)
    String(const char *)
    String& operator=(String&&)
    ~String()
    ~String()*/
}

void test2() {
    String s3("hello");
    String s4("aaaaaaa");
    s3 = s4; // 左值调用赋值

    // String(const char *)
    // String(const char *)
    // String &operator=(const String &)
    // ~String()
    // ~String()
}

void test3() {
    String s1("hello");
    s1 = std::move(s1); // 走移动构造，自赋值，如果不判断自赋值，修改右值置空，那s1也空了
}

int main () {
    test2();
    return 0;
}