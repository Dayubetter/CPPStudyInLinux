//
// Created by dayu on 2026/10/27.
//
#include <string.h>
#include <iostream>
using namespace std;

class CowString {
public:
    CowString();
    CowString(const char *pstr);
    ~CowString();
    CowString(const CowString& rhs);
    CowString& operator=(const CowString& rhs);

    int size() const {
        return strlen(_pstr);
    }

    const char* c_str() const {
        return _pstr;
    }

    int use_count() const {
        return *(int*)(_pstr - kRefcountLength);
    }

    friend
    ostream &operator<< (ostream &os, const CowString &rhs);
private:

    char * myMalloc(const char *pstr = nullptr) {
        if (pstr) {
            return new char[strlen(pstr) + 1 + kRefcountLength]() + kRefcountLength;
        }else {
            return new char[1 + kRefcountLength]() + kRefcountLength;
        }
    }

    void initRefcount() {
        *(int*)(_pstr - kRefcountLength) = 1;
    }

    void increaseRefcount() {
        ++*(int*)(_pstr - kRefcountLength);
    }

    void decreaseRefcount() {
        --*(int*)(_pstr - kRefcountLength);
    }

    void release() {
        decreaseRefcount();
        if (use_count() == 0) {
            delete[] (_pstr - kRefcountLength);
            cout << ">> delete heap" << endl;
        }
        _pstr = nullptr;
    }

    static const int kRefcountLength = 4;
    char * _pstr;
};

ostream &operator<< (ostream &os, const CowString &rhs) {
    os <<rhs._pstr;
    return os;
}

CowString::CowString()
    // :_pstr(new char[1 + kRefcountLength]() + kRefcountLength)
    :_pstr(myMalloc())
{
    cout << "CowString::CowString()" << endl;
    initRefcount();
}

CowString::CowString(const char *pstr)
    :_pstr(myMalloc(pstr))
{
    cout << "CowString::CowString(const char *pstr)" << endl;
    strcpy(_pstr, pstr);
    initRefcount();
}

CowString::~CowString() {
    cout << "CowString::~CowString()" << endl;
    decreaseRefcount();
    if (use_count() == 0) {
        delete[] (_pstr - kRefcountLength);
        cout << ">> delete heap" << endl;
    }
    _pstr = nullptr;
}

CowString::CowString(const CowString &rhs)
    :_pstr(rhs._pstr)
{
    cout << "CowString::CowString(const CowString &rhs)" << endl;
    increaseRefcount();
}

CowString & CowString::operator=(const CowString &rhs) {
    cout << "CowString::operator=(const CowString &rhs)" << endl;
    if (this != &rhs) { // 自赋值判断
        release(); // 尝试回收原本空间
        _pstr = rhs._pstr; // 浅拷贝
        increaseRefcount(); // 新空间引用+1
    }
    return *this;
}

void test0() {
    CowString str1;
    cout << "str1: " << str1 << endl;
    cout << "str1.use_count(): " << str1.use_count() << endl;

    cout << endl;
    CowString str2 = str1;
    cout << "str1: " << str1 << endl;
    cout << "str2: " << str2 << endl;
    cout << "str1.use_count(): " << str1.use_count() << endl;
    cout << "str2.use_count(): " << str2.use_count() << endl;

    cout << endl;
    CowString str3("hello world");
    CowString str4 = str3;
    cout << "str3: " << str3 << endl;
    cout << "str4: " << str4 << endl;
    cout << "str3.use_count(): " << str3.use_count() << endl;
    cout << "str4.use_count(): " << str4.use_count() << endl;

    cout << endl;
    str2 = str3;
    cout << "str1: " << str1 << endl;
    cout << "str2: " << str2 << endl;
    cout << "str3: " << str3 << endl;
    cout << "str4: " << str4 << endl;
    cout << "str1.use_count(): " << str1.use_count() << endl;
    cout << "str2.use_count(): " << str2.use_count() << endl;
    cout << "str3.use_count(): " << str3.use_count() << endl;
    cout << "str4.use_count(): " << str4.use_count() << endl;
}

int main() {
    test0();
    return 0;
}