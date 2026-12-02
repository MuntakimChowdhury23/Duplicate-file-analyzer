#ifndef CONVERT_H
#define CONVERT_H

#include <string>

struct Entry {
    std::string stamp;
    std::string level;
    std::string msg;
};

bool isRecordStart(const std::string &line);
bool isOpenRecord(const std::string &line);
bool isHeader(const std::string &line);
bool convertLine(const std::string &line, Entry &e);

#endif
