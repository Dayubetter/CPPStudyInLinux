//
// Created by dayu on 2026/11/4.
//
#include <iostream>
#include <set>
#include <map>
#include <string>
#include <utility>
using namespace std;

void test0(){
    map<int,string> number = {
        {1,"hello"},
        {2,"world"},
        {3,"nihao"},
        pair<int,string>(4,"shanghai"),
        pair<int,string>(5,"nihao"),
        make_pair(9,"shenzhen"),
        make_pair(3,"beijing"), // 保留第一次存在的nihao
        make_pair(6,"shanghai")
    };

    for (auto num : number) {
        cout << num.first << " " << num.second << endl;
    }
    cout << endl;

    // 使用迭代器方式遍历map，注意访问map的元素pair的内容时的写法
    map<int,string>::iterator it = number.begin();
    while(it != number.end()){
        cout << (*it).first << " " << it->second << endl;
        ++it;
    }
    cout << endl;
}

void test1() {
    map<int,string> nums = {
        {1,"hello"},
        {2,"world"},
        {4,"nihao"},
        {5,"shanghai"},
        {3,"beijing"},
    };
    // 查找
    size_t cnt = nums.count(20);
    cout << cnt << endl;

    // auto it = nums.find(3);
    map<int,string>::iterator it = nums.find(3);
    if (it != nums.end()) {
        cout << "find:" << it->first << " " << it->second << endl;
    }
    cout << endl;
}

void test2() {
    // 插入
    map<int,string> nums = {
        {1,"C++"},
        {3,"C#"},
        {4,"JAVA"},
        {2,"C"}
    };
    pair<map<int,string>::iterator,bool> ret =
    nums.insert(pair<int,string>(5,"Python"));

    if (ret.second == true) {
        cout << (*(ret.first)).first << " " << ret.first->second << endl;
    }
}

void test3() {
    map<int,string> nums = {
        {1,"C++"},
        {3,"C#"},
        {4,"JAVA"},
        {2,"C"}
    };

    cout << nums[1] << endl;
    cout << nums[2] << endl;
    cout << endl;

    for (auto &num : nums) {
        cout << num.first << " " << num.second << endl;
    }
    cout << endl;
    nums[2] = "reset";
    nums[5] = "reset5";
    for (auto &num : nums) {
        cout << num.first << " " << num.second << endl;
    }
    cout << endl;
}

int main() {
    test0();
    test1();
    test2();
    test3();
    return 0;
}