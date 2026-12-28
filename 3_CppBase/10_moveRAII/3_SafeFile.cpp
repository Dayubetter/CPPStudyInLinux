//
// Created by dayu on 2026/12/28.
//

#include <iostream>
using namespace std;

class SafeFile {
public:
    // 构造函数中接管资源
    SafeFile(FILE *fp)
        :_fp(fp)
    {
        cout << "SafeFile::SafeFile()" << endl;
    }

    ~SafeFile() {
        cout << "SafeFile::~SafeFile()" << endl;
        if (_fp) {
            fclose(_fp);
            _fp = nullptr;
            cout << "fclose(_fp)" << endl;
        }
    }

    // 提供一些访问方法
    void write(const string &msg) {
        fwrite(msg.c_str(), 1, msg.size(), _fp);
    }


private:
    FILE * _fp;
};

void test0() {
    string msg("hello,world");
    FILE * fp = fopen("test.txt", "a+");
    SafeFile sf(fp);
    sf.write(msg);
    // fclose(fp); // free(): double free detected in tcache 2
}

void test1() {
    // 推荐写法
    string msg("hello,world");
    SafeFile sf(fopen("test.txt", "a+"));
    sf.write(msg);
}

int main() {
    test1();
    return 0;
}