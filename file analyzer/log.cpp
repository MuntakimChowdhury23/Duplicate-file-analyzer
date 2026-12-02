#include "log.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>

struct Entry {
    std::string stamp;
    std::string level;
    std::string msg;
};

std::string upper(std::string text) {
    for (char &c : text)
        c = std::toupper(static_cast<unsigned char>(c));
    return text;
}

static bool parseLine(const std::string &line, Entry &e) {
    std::istringstream in(line);
    std::string date, time;

    if (!(in >> date >> time >> e.level))
        return false;

    std::getline(in >> std::ws, e.msg);
    e.stamp = date + " " + time;

    return e.level == "ERROR" || e.level == "WARNING" || e.level == "INFO";
}

static bool matches(const Entry &e, const Options &opt) {
    if (!opt.level.empty() && e.level != opt.level)
        return false;
    if (!opt.key.empty() && upper(e.msg).find(upper(opt.key)) == std::string::npos)
        return false;
    if (!opt.from.empty() && e.stamp.substr(0, opt.from.size()) < opt.from)
        return false;
    if (!opt.to.empty() && e.stamp.substr(0, opt.to.size()) > opt.to)
        return false;
    return true;
}

static void addEntry(const Entry &e, const std::string &line, const Options &opt, Stats &s) {
    s.total++;

    if (e.level == "ERROR") {
        s.errors++;
        s.hours[e.stamp.substr(0, 13)]++;
    } else if (e.level == "WARNING") {
        s.warnings++;
    } else {
        s.infos++;
    }

    if (s.first.empty() || e.stamp < s.first)
        s.first = e.stamp;
    if (e.stamp > s.last)
        s.last = e.stamp;

    s.events[e.msg]++;

    bool searching = !opt.level.empty() || !opt.key.empty();
    if (searching || e.level == "ERROR")
        s.lines.push_back(line);
}

bool readLog(const std::string &path, const Options &opt, Stats &s) {
    std::ifstream file(path);
    if (!file)
        return false;

    std::string line;
    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        Entry e;
        if (!parseLine(line, e))
            s.skipped++;
        else if (matches(e, opt))
            addEntry(e, line, opt, s);
    }
    return true;
}

void printReport(std::ostream &out, const Stats &s, const Options &opt) {
    out << "===== Log Summary =====\n";
    out << "Entries:  " << s.total << "\n";
    out << "Errors:   " << s.errors << "\n";
    out << "Warnings: " << s.warnings << "\n";
    out << "Info:     " << s.infos << "\n";
    out << "Skipped:  " << s.skipped << "\n";

    if (s.total == 0) {
        out << "\nNo matching entries.\n";
        return;
    }

    out << "\nFirst entry: " << s.first << "\n";
    out << "Last entry:  " << s.last << "\n";

    std::vector<std::pair<std::string, int>> top(s.events.begin(), s.events.end());
    std::stable_sort(top.begin(), top.end(), [](const auto &a, const auto &b) {
        return a.second > b.second;
    });

    out << "\nTop events:\n";
    for (size_t i = 0; i < top.size() && i < static_cast<size_t>(opt.top); i++)
        out << "  " << top[i].second << "x  " << top[i].first << "\n";

    if (!s.hours.empty()) {
        out << "\nErrors per hour:\n";
        for (const auto &h : s.hours)
            out << "  " << h.first << ":00  " << h.second << "\n";
    }

    if (!s.lines.empty()) {
        bool searching = !opt.level.empty() || !opt.key.empty();
        out << (searching ? "\nMatching lines:\n" : "\nError lines:\n");
        for (const auto &line : s.lines)
            out << "  " << line << "\n";
    }
}
