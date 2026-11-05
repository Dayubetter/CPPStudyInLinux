//
// Created by dayu on 2026/11/4.
//
#include <iostream>
#include <set>
#include <string>
#include <utility>
using namespace std;

void test0() {
    set<int> nums;
    set<int> nums2{1,2,3};
    set<int> nums3 = {1,2,5,12,6,7,3,8,3}; // 默认去重，升序排列

    set<int> nums4 = nums2;
    set<int> nums5(nums3.begin(), --nums3.end());

    // 增强for
    for (auto num : nums5) {
        cout << num << " ";
    }
    cout << endl;
    // 迭代器
    auto it = nums3.begin();
    for (; it != nums3.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
}

void test1() {
    set<int> nums{1,2,3,4,6,7,6};
    int key = 5;
    size_t cnt0 = nums.count(key);
    cout << cnt0 << endl;
    size_t cnt = nums.count(3);
    cout << cnt << endl;

    cout << endl;
    set<int>::iterator it = nums.find(key);
    if (it == nums.end()) {
        cout << key << " not found" << endl;
    }else {
        cout << key << " found" << endl;
    }
}

// pair
void test2() {
    pair<int,string> pa = {1,"hello"};
    cout << pa.first << " " << pa.second << endl;
}

// set 插入
void test3() {
    set<int> nums{1,2,3,4,5,6};
    auto ret = nums.insert(6);
    if (ret.second) {
        cout << *(ret.first) << " " << ret.second << endl;
    }
    cout << "ret.second:" << ret.second << endl;
    nums.insert(7);

    for (auto num : nums) {
        cout << num << " ";
    }
    cout << endl;

    int arr[5] = {18,41,35,2,98};
    nums.insert(arr, arr + 5); // 左闭右开，迭代器
    for (auto num : nums) {
        cout << num << " ";
    }
    cout << endl;

    set<int> nums2{100,124,553};
    nums.insert(nums2.begin(), nums2.end());
    cout << endl;
    for (auto num : nums) {
        cout << num << " ";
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