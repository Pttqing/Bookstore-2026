#ifndef BOOKSTORE_LOGMANAGER_HPP
#define BOOKSTORE_LOGMANAGER_HPP

class LogManager {
private:
    LogManager();
public:
    void ShowFinance(int count);
    void ReportFinance();
    void ReportEmployee();
    void ShowLog();
};

#endif