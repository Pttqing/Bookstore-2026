#ifndef BOOKSTORE_LOGMANAGER_HPP
#define BOOKSTORE_LOGMANAGER_HPP
#include "MemoryRiver.hpp"
struct Finance{
    double val;
    int pre;
};
class LogManager {
private:
    MemoryRiver<Finance, 2> finance_river;
    int finance_head_pos, finance_size;
public:
    LogManager();
    int getFiananceSize();
    std::pair<double, double> ShowFinance(int count);
    void InsertFianance(double finance);
    // void ReportFinance();
    // void ReportEmployee();
    // void ShowLog();
};

#endif