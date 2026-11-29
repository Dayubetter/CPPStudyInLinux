//
// Created by dayu on 2026/11/28.
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
#include <map>
#include <string>
using namespace std;

class TextQuery
{
public:
    //避免频繁扩容
    TextQuery() {
        _lines.reserve(200);
    }

    //读取文件，处理内容，将需要的信息
    void readFile(const string & filename) {
        ifstream ifs(filename);
        if (!ifs) {
            cerr << "Error opening file " << filename << endl;
            return;
        }
        string line;
        int lineNumber = 1;
        while (getline(ifs, line)) {
            // 读一行把原始信息保存vector
            _lines.push_back(line);

            // 对读取的一行的内容进行处理
            dealLine(line);
            istringstream iss(line);
            string word;
            while (iss >> word) {
                // 统计和单词和出现次数
                ++_dict[word];
                _wordNumbers[word].insert(lineNumber);
            }
            lineNumber++;
        }
    }

    void dealLine(string &line) {
        // 不应该直接舍弃与符号连在一起的单词，替换空格
        for (auto &ch : line) {
            unsigned char c = static_cast<unsigned char>(ch);
            if (!isalpha(c)) {
                ch = ' ';
            } else if (isupper(c)) {
                ch = tolower(c);
            }
        }
    }

    //查找单词
    void query(const string & word) {
        cout << "---------------------------------" << endl;
        int count = _dict[word];
        cout << word << " occurs " << count << " times" << endl;

        set<int> lineNumbers = _wordNumbers[word];
        for (auto& num: lineNumbers) {
            cout << "(line" << num << ")"
            << _lines[num - 1] << endl;
        }

        cout << "---------------------------------" << endl;
    }
private:
    //把每一行的原始信息存储下来
    vector<string> _lines;
    //单词和行号
    map<string, set<int> > _wordNumbers;
    //单词和词频
    map<string, int> _dict;
};

//程序测试用例
int main(int argc, char *argv[])
{
    string queryWord("the");
    TextQuery tq;
    tq.readFile("china_daily.txt");
    tq.query(queryWord);
    return 0;
}