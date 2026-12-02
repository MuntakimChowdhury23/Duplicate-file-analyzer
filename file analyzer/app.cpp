#include "app.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

static bool validDate(const std::string &text) {
    const std::string mask = "0000-00-00 00:00:00";
    if (text.size() != 10 && text.size() != 16 && text.size() != 19)
        return false;

    for (size_t i = 0; i < text.size(); i++) {
        bool digit = text[i] >= '0' && text[i] <= '9';
        if (mask[i] == '0' ? !digit : text[i] != mask[i])
            return false;
    }

    auto inRange = [&](size_t pos, int low, int high) {
        if (pos >= text.size())
            return true;
        int n = std::stoi(text.substr(pos, 2));
        return n >= low && n <= high;
    };

    return inRange(5, 1, 12) && inRange(8, 1, 31) && inRange(11, 0, 23) &&
           inRange(14, 0, 59) && inRange(17, 0, 59);
}

static bool validCount(const std::string &text) {
    if (text.empty() || text.size() > 6)
        return false;
    if (text.find_first_not_of("0123456789") != std::string::npos)
        return false;
    return std::stoi(text) > 0;
}

bool setOption(Options &opt, const std::string &flag, const std::string &value) {
    if (value.empty())
        return false;

    if (flag == "-level") {
        std::string level = upper(value);
        if (level != "ERROR" && level != "WARNING" && level != "INFO")
            return false;
        opt.level = level;
    } else if (flag == "-find") {
        opt.key = value;
    } else if (flag == "-from" && validDate(value)) {
        opt.from = value;
    } else if (flag == "-to" && validDate(value)) {
        opt.to = value;
    } else if (flag == "-top" && validCount(value)) {
        opt.top = std::stoi(value);
    } else if (flag == "-save") {
        opt.save = value;
    } else {
        return false;
    }
    return true;
}

bool run(const std::vector<std::string> &files, const Options &opt) {
    Stats s;
    for (const auto &path : files) {
        if (!readLog(path, opt, s)) {
            std::cerr << "Could not open " << path << "\n";
            return false;
        }
    }

    printReport(std::cout, s, opt);

    if (opt.save.empty())
        return true;

    for (const auto &path : files) {
        std::error_code ec;
        if (std::filesystem::equivalent(path, opt.save, ec)) {
            std::cerr << "Report file cannot be a log file\n";
            return false;
        }
    }

    std::ofstream out(opt.save);
    printReport(out, s, opt);
    out.close();

    if (!out) {
        std::cerr << "Could not save " << opt.save << "\n";
        return false;
    }

    std::cout << "\nSaved to " << opt.save << "\n";
    return true;
}
