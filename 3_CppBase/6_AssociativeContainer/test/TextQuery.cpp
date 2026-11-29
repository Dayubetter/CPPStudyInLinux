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

/**
 *文本查询
该程序将读取用户指定的任意文本文件【当前目录下的china_daily.txt】，然后允许用户从该文件中查找单词。查询的结果是该单词出现的次数，并列出每次出现所在的行。如果某单词在同一行中多次出现，程序将只显示该行一次。行号按升序显示。

要求：
a. 它必须允许用户指明要处理的文件名字。

b. 程序将存储该文件的内容，以便输出每个单词所在的原始行。
vector< string > lines;

c. 它必须将每一行分解为各个单词，并记录每个单词所在的所有行。
在输出行号时，应保证以升序输出，并且不重复。

map<string, set< int > > wordNumbers;
map<string, int> dict;

d. 对特定单词的查询将返回出现该单词的所有行的行号。

e. 输出某单词所在的行文本时，程序必须能根据给定的行号从输入
文件中获取相应的行。

示例：
使用提供的文件内容，然后查找单词 "element"。输出的前几行为：
\---------------------------------------------
element occurs 125 times.
(line 62) element with a given key.
(line 64) second element with the same key.
(line 153) element |==| operator.
(line 250) the element type.
(line 398) corresponding element.
\---------------------------------------------

 */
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