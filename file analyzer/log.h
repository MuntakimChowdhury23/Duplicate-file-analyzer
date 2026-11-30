#ifndef LOG_H
#define LOG_H

#include <map>
#include <string>
#include <vector>

struct Stats {
    int total = 0;
    int errors = 0;
    int warnings = 0;
    int infos = 0;
    int skipped = 0;
    std::string first;
    std::string last;
    std::map<std::string, int> events;
    std::vector<std::string> errorLines;
};

bool readLog(const std::string &path, Stats &s);
void printReport(const Stats &s);

#endif
