#include "LogManager.h"
#include <filesystem>

LogManager::LogManager() : finance_river("finance_log_file") {
    if (!std::filesystem::exists("finance_log_file")) {
        finance_river.initialise();
        finance_river.write_info(0, 1);
        finance_river.write_info(0, 2);
        finance_head_pos = finance_size = 0;
    } else {
        finance_river.get_info(finance_size, 1);
        finance_river.get_info(finance_head_pos, 2);
    }
}
std::pair<double, double> LogManager::ShowFinance(int count) {
    double in_res = 0, out_res = 0;
    Finance tmp;
    int now_pos = finance_head_pos;
    while (count--) {
        finance_river.read(tmp, now_pos);
        if (tmp.val > 0) {
            in_res += tmp.val;
        } else {
            out_res += -tmp.val;
        }
        now_pos = tmp.pre;
    }
    return std::make_pair(in_res, out_res);
}
void LogManager::InsertFinance(double finance) {
    finance_size++;
    Finance tmp;
    tmp.pre = finance_head_pos;
    tmp.val = finance;
    finance_head_pos = finance_river.write(tmp);
    finance_river.write_info(finance_size, 1);
    finance_river.write_info(finance_head_pos, 2);
}
int LogManager::getFinanceSize() {
    return finance_size;
}