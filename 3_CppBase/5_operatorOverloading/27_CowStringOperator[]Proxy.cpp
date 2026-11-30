//
// Created by dayu on 2026/10/27.
//
#include <string.h>
#include <iostream>
using namespace std;

class CowString {
    class CharProxy {
        public:
            // str1[0]得到的CharProxy对象
            // str1.operator[](0);
            // 得到的返回值是CharProxy(str1.0)的副本
            // 根据构造函数可以得知_self绑定到了str1，_idx保存了下标0
            //
            CharProxy(CowString& self,size_t idx)
                :_self(self)
                ,_idx(idx)
            {
            }
            // str1[0] = str3[2] = 'X'
            char operator=(char ch);

            char operator=(const CharProxy& rhs) {
                // 伪代码
                _self._pstr[_idx] = rhs._self._pstr[rhs._idx];
                return _self._pstr[_idx];
            }

            // 类型转换函数
            operator char() {
                return _self._pstr[_idx];
            }

            // friend ostream &operator<< (ostream &os, const CharProxy &rhs);
        private:
            CowString & _self;
            size_t _idx;
    };
public:
    CowString();
    CowString(const char *pstr);
    ~CowString();
    CowString(const CowString& rhs);
    CowString& operator=(const CowString& rhs);

    // char &operator[](size_t index);
    // str1[0]创建出来的CharProxy局部对象，不加&
     CharProxy operator[](size_t index);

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

    /*friend
    ostream &operator<< (ostream &os, const CharProxy &rhs);*/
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
#if 0
char &CowString::operator[](size_t index) {
    if (index < size()) {
        if (use_count() > 1 ) {
            // 1.原本空间引用计数-1
            decreaseRefcount();
            // 2.深拷贝
            char * temp = myMalloc(_pstr);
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
#endif
// str1[0]
// 创建CharProxy对象能够提供的材料只有CowString对象和下标
CowString::CharProxy CowString::operator[](size_t index) {
    return CharProxy(*this, index);
}

char CowString::CharProxy::operator=(char ch) {
    if (_idx < _self.size()) {
        if (_self.use_count() > 1 ) {
            // 1.原本空间引用计数-1
            _self.decreaseRefcount();
            // 2.深拷贝
            char * temp = _self.myMalloc(_self._pstr);
            strcpy(temp, _self._pstr);
            // 3.str3的指针修改指向
            _self._pstr = temp;
            // 初始化新空间的引用计数；
            _self.initRefcount();
        }
        // 完成赋值操作
        // 通过内部类对象的数据成员的操作改变了创建出这个内部类对象的CowString对象的内容
        _self._pstr[_idx] = ch;
        return _self._pstr[_idx];
    }else {
        cout << "out of range" << endl;
        static char nullchar = '\0';
        return nullchar;
    }
}
#if 0

// 需要访问内部类的私有成员，所以要声明内部类的有元函数
// 同时要访问外部类的私有成员类型CharProxy，所以声明外部类的有元函数
ostream &operator<< (ostream &os, const CowString::CharProxy &rhs) {
    if (rhs._idx < rhs._self.size()) {
        os << rhs._self._pstr[rhs._idx];
    }else {
        cout << "out of range" << endl;
        static char nullchar = '\0';
    }
}
#endif


void test0() {
    CowString str1("world");
    CowString str2(str1);
    cout << str1[0] << endl; // 会尝试调用类型转换函数
    str1[0] = 'W';
    cout << str1 << endl;
    cout << str2 << endl;
    cout << "str1.use_count(): " << str1.use_count() << endl;
    cout << "str2.use_count(): " << str2.use_count() << endl;
}

void test1() {
    // 有待完善
    CowString str1("world");
    CowString str2("hello");
    str1[0] = str2[1];
    cout << str1 << endl;
    cout << str2 << endl;
}

void test2() {
    CowString str1("world");
    char ch = 'X';
    // 用类型转换函数
    ch = str1[0];
    cout << ch << endl;
}

int main() {
    test0();
    return 0;
}