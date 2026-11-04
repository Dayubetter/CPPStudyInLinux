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

    char &operator[](size_t index);

    size_t size() const {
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

// TODO
char &CowString::operator[](size_t index) {
    if (index < size()) {
        if (use_count() > 1 ) {
            // 1.原本空间引用计数-1
            decreaseRefcount();
            // 2.深拷贝
            char * temp = (char *)malloc(strlen((_pstr)+1));
            strcpy(temp, _pstr);
            // 3.str3的指针修改指向
            _pstr = temp;
            // 初始化新空间的引用计数；
            initRefcount();
        }
        return _pstr[index];
    }else {
        cout << "out of range" << endl;
        static char nullchar = '\0';
        return nullchar;
    }
}

void test0() {
    CowString str1("world");
    CowString str2(str1);
    cout << str1[0] << endl;
    str1[0] = 'W';
    cout << str1 << endl;
    cout << str2 << endl;
}

int main() {
    test0();
    return 0;
}