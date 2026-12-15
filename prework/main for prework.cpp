#include <iostream>
#include <vector>
#include "database.h"

int main() {
    DataBase x("");
    int n;
    std::cin >> n;
    while (n--) {
        std::string op, index;
        int val;
        std::cin >> op;
        if (op == "insert") {
            std::cin >> index >> val;
            x.insert(index, val);
        } else if (op == "delete") {
            std::cin >> index >> val;
            x.erase(index, val);
        } else {
            std::cin >> index;
            std::vector<int> res = x.find(index);
            if (res.size() == 0) {
                std::cout << "null\n";
                continue;
            }
            for (int i = 0; i < res.size(); i++) {
                std::cout << res[i] << " ";
            }
            std::cout << "\n";
        }
    }
}