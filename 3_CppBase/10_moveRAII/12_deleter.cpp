//
// Created by dayu on 2026/12/30.
//
#include <iostream>
#include <memory>
using namespace std;

void test0() {
    string msg("hello,world\n");
    FILE * fp = fopen("test1.txt","a+");
    fwrite(msg.c_str(),1,msg.size(),fp);
    fclose(fp);
}

void test1() {
    string msg("hello,world\n");
    unique_ptr<FILE> up(fopen("test1.txt","a+"));
    fwrite(msg.c_str(),1,msg.size(),up.get());
    // 如果没有手动fclose，无法将缓冲区中的内容写入文件
    // 因为up销毁时并没有自动调用fclose
    // 如果手动fclose又会doublefree
    // fclose(up.get);
}

struct FILECloser {
    void operator()(FILE * fp) {
        if (fp) fclose(fp);
        cout << "fclose(fp)" << endl;
    }
};

void test2() {
    string msg("hello,world\n");
    unique_ptr<FILE,FILECloser> up(fopen("test1.txt","a+"));
    fwrite(msg.c_str(),1,msg.size(),up.get());
    // fclose(up.get);
}


void test3() {
    string msg("hello,world\n");
    FILECloser fc;
    shared_ptr<FILE> sp(fopen("test2.txt","a+") ,fc);
    fwrite(msg.c_str(),1,msg.size(),sp.get());
}

int main () {
    test3();
    return 0;
}