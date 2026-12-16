#include "database.h"
#include <cstring>
#include <filesystem>
#include <fstream>

bool Key::operator < (const Key &x1) const {
    int res = std::strcmp(index, x1.index);
    if (res < 0) {
        return true;
    }
    if (res > 0) {
        return false;
    }
    return value < x1.value;
}

DataBase::DataBase(std::string Name) : head_river(Name + "_head_file"), content_river(Name + "_content_file") {
    if (!std::filesystem::exists(Name + "_head_file") || !std::filesystem::exists(Name + "_content_file")) {
        head_river.initialise();
        content_river.initialise();
        head_river.write_info(0, 1);
        head_pos = 0;
    } else {
        head_river.get_info(head_pos, 1);
    }
}

int DataBase::getHeadPos(const Key &key) {
    if (head_pos == 0) {
        return 0;
    }
    int now_pos = head_pos;
    HeadNode now_head;
    while (now_pos) {
        head_river.read(now_head, now_pos);
        if (!(now_head.max_key < key)) {
            return now_pos;
        }
        if (!now_head.nxt) {
            return now_pos;
        }
        now_pos = now_head.nxt;
    }
}

void DataBase::getKey(Key &res, std::string s, int value) {
    res.value = value;
    for (int i = 0; i < s.size(); i++) {
        res.index[i] = s[i];
    }
    res.index[s.size()] = '\0';
}

int DataBase::getContentPos(const Contents &contents, const Key &x, int size) {
    int l = 0, r = size;
    while (l < r) {
        int mid = (l + r) / 2;
        if (contents.content[mid] < x) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return l;
}
void DataBase::merge(int pos) {
    while (1) {
        HeadNode tmp;
        head_river.read(tmp, pos);
        if (tmp.pre != 0 && tryMerge(tmp.pre)) {
            pos = tmp.pre;
            continue;
        }
        if (tmp.nxt != 0 && tryMerge(pos)) {
            continue;
        }
        break;
    }
}
bool DataBase::tryMerge(int left_pos) {
    HeadNode left;
    head_river.read(left, left_pos);
    int right_pos = left.nxt;
    if (!right_pos) {
        return 0;
    }
    HeadNode right;
    head_river.read(right, right_pos);
    if (right.content_size + left.content_size > BlockSize) {
        return 0;
    }
    Contents left_contents, right_contents;
    content_river.read(left_contents, left.content_pos);
    content_river.read(right_contents, right.content_pos);
    for (int i = 0; i < right.content_size; i++) {
        left_contents.content[i + left.content_size] = right_contents.content[i];
    }
    left.min_key = left_contents.content[0];
    left.content_size += right.content_size;
    left.max_key = left_contents.content[left.content_size - 1];
    left.nxt = right.nxt;

    content_river.update(left_contents, left.content_pos);
    if (right.nxt) {
        HeadNode tmp;
        head_river.read(tmp, right.nxt);
        tmp.pre = right.pre;
        head_river.update(tmp, right.nxt);
    }
    head_river.update(left, left_pos);
    return 1;
}

void DataBase::split(HeadNode &head, int head_pos, Contents contents) {
    HeadNode head1, head2;
    head1.content_size = head.content_size / 2;
    head2.content_size = head.content_size - head1.content_size;
    head1.min_key = head.min_key;
    head1.max_key = contents.content[head1.content_size - 1];
    head2.max_key = head.max_key;
    head2.min_key = contents.content[head1.content_size];

    Contents contents1, contents2;
    for (int i = 0; i < head1.content_size; i++) {
        contents1.content[i] = contents.content[i];
    }
    for (int i = head1.content_size; i < head.content_size; i++) {
        contents2.content[i - head1.content_size] = contents.content[i];
    }
    head1.content_pos = head.content_pos;
    content_river.update(contents1, head1.content_pos);
    head2.content_pos = content_river.write(contents2);

    head1.pre = head.pre;
    head2.pre = head_pos;
    head2.nxt = head.nxt;
    head1.nxt = head_river.write(head2);
    head_river.update(head1, head_pos);

    if (head.nxt != 0) {
        HeadNode tmp;
        head_river.read(tmp, head.nxt);
        tmp.pre = head1.nxt;
        head_river.update(tmp, head.nxt);
    }
}

void DataBase::insert(std::string index, int value) {
    Key temp;
    getKey(temp, index, value);
    if (head_pos == 0) {
        Contents new_content;
        new_content.content[0] = temp;
        int new_content_pos = content_river.write(new_content);

        HeadNode new_head;
        new_head.content_pos = new_content_pos;
        new_head.content_size = 1;
        new_head.max_key = new_head.min_key = temp;
        new_head.nxt = new_head.pre = 0;

        head_pos = head_river.write(new_head);
        head_river.write_info(head_pos, 1);
        return;
    }
    int now_head_pos = getHeadPos(temp);
    HeadNode now_head;
    head_river.read(now_head, now_head_pos);
    Contents contents;
    content_river.read(contents, now_head.content_pos);
    int size = now_head.content_size;
    int insert_pos = getContentPos(contents, temp, size);
    
    for (int i = size; i > insert_pos; i--) {
        contents.content[i] = contents.content[i - 1];
    }
    contents.content[insert_pos] = temp;
    now_head.content_size++;
    if (insert_pos == 0) {
        now_head.min_key = temp;
    }
    if (insert_pos == size) {
        now_head.max_key = temp;
    }
    if (now_head.content_size <= BlockSize) {
        head_river.update(now_head, now_head_pos);
        content_river.update(contents, now_head.content_pos);
    } else {
        split(now_head, now_head_pos, contents);
    }
}
void DataBase::erase(std::string index, int value) {
    if (head_pos == 0) {
        return;
    }
    Key temp;
    getKey(temp, index, value);
    int new_head_pos = getHeadPos(temp);
    HeadNode head;
    head_river.read(head, new_head_pos);
    Contents contents;
    content_river.read(contents, head.content_pos);
    int erase_pos = getContentPos(contents, temp, head.content_size);
    if (erase_pos >= head.content_size || temp < contents.content[erase_pos]) {
        return ;
    }
    for (int i = erase_pos; i < head.content_size - 1; i++) {
        contents.content[i] = contents.content[i + 1];
    }
    head.content_size--;
    if (head.content_size == 0) {
        int pre = head.pre, nxt = head.nxt;
        if (pre != 0) {
            HeadNode pre_head;
            head_river.read(pre_head, pre);
            pre_head.nxt = head.nxt;
            head_river.update(pre_head, pre);
        } else {
            head_pos = nxt;
            head_river.write_info(head_pos, 1);
        }
        if (nxt != 0) {
            HeadNode nxt_head;
            head_river.read(nxt_head, nxt);
            nxt_head.pre = head.pre;
            head_river.update(nxt_head, nxt);
        }

        if (pre != 0) {
            merge(pre);
        } else if (nxt != 0) {
            merge(nxt);
        }
        return ;
    }
    head.min_key = contents.content[0];
    head.max_key = contents.content[head.content_size - 1];
    head_river.update(head, new_head_pos);
    content_river.update(contents, head.content_pos);
    merge(new_head_pos);
}
std::vector<int> DataBase::find(std::string index) {
    std::vector<int> res;
    if (!head_pos) {
        return res;
    }
    Key tmp;
    getKey(tmp, index, 0);
    int head_pos = getHeadPos(tmp);
    HeadNode head;
    bool isFirstBlock = 1;
    while (head_pos) {
        head_river.read(head, head_pos);
        Contents contents;
        content_river.read(contents, head.content_pos);
        int pos;
        if (isFirstBlock) {
            pos = getContentPos(contents, tmp, head.content_size);
        } else {
            pos = 0;
        }
        isFirstBlock = 0;
        for (int i = pos; i < head.content_size; i++) {
            if (std::strcmp(tmp.index, contents.content[i].index) == 0) {
                res.push_back(contents.content[i].value);
            } else {
                return res;
            }
        }
        head_pos = head.nxt;
    }
    return res;
}
std::vector<int> DataBase::getall() {
    std::vector<int> res;
    if (!head_pos) {
        return res;
    }
    HeadNode head;
    int now_pos = head_pos;
    while (now_pos) {
        head_river.read(head, now_pos);
        Contents contents;
        content_river.read(contents, head.content_pos);
        for (int i = 0; i < head.content_size; i++) {
            res.push_back(contents.content[i].value);
        }
        now_pos = head.nxt;
    }
    return res;
}