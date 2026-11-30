#include "log.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

static bool parseLine(const std::string &line, Stats &s) {
    std::istringstream in(line);
    std::string date, time, level, msg;

    if (!(in >> date >> time >> level))
        return false;

    std::getline(in >> std::ws, msg);

    if (level == "ERROR") {
        s.errors++;
        s.errorLines.push_back(line);
    } else if (level == "WARNING") {
        s.warnings++;
    } else if (level == "INFO") {
        s.infos++;
    } else {
        return false;
    }

    std::string stamp = date + " " + time;
    if (s.first.empty() || stamp < s.first)
        s.first = stamp;
    if (stamp > s.last)
        s.last = stamp;

    s.events[msg]++;
    return true;
}

bool readLog(const std::string &path, Stats &s) {
    std::ifstream file(path);
    if (!file)
        return false;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        if (parseLine(line, s))
            s.total++;
        else
            s.skipped++;
    }
    return true;
}

void printReport(const Stats &s) {
    std::cout << "===== Log Summary =====\n";
    std::cout << "Entries:  " << s.total << "\n";
    std::cout << "Errors:   " << s.errors << "\n";
    std::cout << "Warnings: " << s.warnings << "\n";
    std::cout << "Info:     " << s.infos << "\n";
    std::cout << "Skipped:  " << s.skipped << "\n";

    if (s.total == 0)
        return;

    std::cout << "\nFirst entry: " << s.first << "\n";
    std::cout << "Last entry:  " << s.last << "\n";

    std::vector<std::pair<std::string, int>> top(s.events.begin(), s.events.end());
    std::stable_sort(top.begin(), top.end(), [](const auto &a, const auto &b) {
        return a.second > b.second;
    });

    std::cout << "\nTop events:\n";
    for (size_t i = 0; i < top.size() && i < 5; i++)
        std::cout << "  " << top[i].second << "x  " << top[i].first << "\n";

    if (!s.errorLines.empty()) {
        std::cout << "\nError lines:\n";
        for (const auto &e : s.errorLines)
            std::cout << "  " << e << "\n";
    }
}
