#ifndef LOG_H
#define LOG_H

#include <map>
#include <ostream>
#include <string>
#include <vector>

struct Options {
    std::string level;
    std::string key;
    std::string from;
    std::string to;
    std::string save;
    int top = 5;
};

struct Stats {
    int total = 0;
    int errors = 0;
    int warnings = 0;
    int infos = 0;
    int skipped = 0;
    std::string first;
    std::string last;
    std::map<std::string, int> events;
    std::map<std::string, int> hours;
    std::vector<std::string> lines;
};

std::string upper(std::string text);
bool readLog(const std::string &path, const Options &opt, Stats &s);
void printReport(std::ostream &out, const Stats &s, const Options &opt);

#endif
