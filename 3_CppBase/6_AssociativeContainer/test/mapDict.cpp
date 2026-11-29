//
// Created by dayu on 2026/11/10.
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
using std::cerr;
using std::cout;
using std::endl;
using std::string;
using std::map;
using std::ifstream;
using std::ofstream;
using std::istringstream;

/*统计一篇英文(The_Holy_Bible.txt)文章中出现的单词和词频。

输入：某篇文章的绝对路径

输出：词典文件dict.txt（词典中的内容为每一行都是一个“单词 词频”）*/

class Dictionary {
public:
    void read(const std::string &filename) {
        ifstream ifs(filename);
        if (!ifs.is_open()) {
            cerr << "Cannot open file " << filename << endl;
            return;
        }
        // string word;
        // while (ifs >> word) {}
        string line;
        while (getline(ifs, line)) {
            istringstream iss(line);
            string word;
            while (iss >> word) {
                // 处理单词
                dealWord(word);

                // 尝试加入到map
                if (word != string()) {
                    ++_dict[word];
                }
            }
        }
    }

    void dealWord(string &word) {
        auto it = word.begin();
        while (it != word.end()) {
            if (!isalpha(*it)) {
                it = word.erase(it);
            }else {
                ++it;
            }
        }
    }

    void store(const std::string &filename) {
        ofstream ofs(filename);
        if (!ofs.is_open()) {
            cerr << "Cannot open file " << filename << endl;
            return;
        }
        map<string, int>::iterator it = _dict.begin();
        for (; it != _dict.end(); ++it) {
            ofs << it->first << " " << it->second << endl;
        }
        ofs.close();
    }

private:
    map<string,int> _dict;
};

void test0() {
    Dictionary dict;
    dict.read("The_Holy_Bible.txt");
    dict.store("test.dat");
}

int main() {
    test0();
}