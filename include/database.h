#ifndef BOOKSTORE_DATABASE_HPP
#define BOOKSTORE_DATABASE_HPP

#include <cstring>
#include <string>
#include <vector>
#include "MemoryRiver.hpp"

const int IndexSize = 64;
const int BlockSize = 1024;

struct Key {
    char index[IndexSize + 1];
    int value;
    bool operator < (const Key &x1) const;
};
struct HeadNode {
    Key min_key, max_key;
    int nxt, pre;
    int content_pos;
    int content_size;
};
struct Contents {
    Key content[BlockSize + 1];
};
class DataBase {
private:
    MemoryRiver<HeadNode, 1> head_river;//存储头的文件
    MemoryRiver<Contents, 1> content_river;//存储内容的文件
    int head_pos;//第一个头的文件位置
    void getKey(Key &x, std::string index, int value);
    int getHeadPos(const Key &key);
    int getContentPos(const Contents &contents, const Key &x, int size);
    void split(HeadNode &head, int head_pos, Contents contents);
    bool tryMerge(int left_pos);
    void merge(int pos);
public:
    DataBase(std::string Name);
    void insert(std::string index, int value);
    void erase(std::string index, int value);
    std::vector<int> find(std::string index);
    std::vector<int> getall();
};



#endif //database