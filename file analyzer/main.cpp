#include "log.h"

#include <filesystem>
#include <fstream>
#include <iostream>

static void usage() {
    std::cerr << "Usage: logan <file> [options]\n"
              << "  -level <ERROR|WARNING|INFO>\n"
              << "  -find <word>\n"
              << "  -from <YYYY-MM-DD>\n"
              << "  -to <YYYY-MM-DD>\n"
              << "  -save <report file>\n";
}

static bool validDate(const std::string &text) {
    const std::string mask = "0000-00-00 00:00:00";
    if (text.size() != 10 && text.size() != 16 && text.size() != 19)
        return false;

    for (size_t i = 0; i < text.size(); i++) {
        bool digit = text[i] >= '0' && text[i] <= '9';
        if (mask[i] == '0' ? !digit : text[i] != mask[i])
            return false;
    }
    return true;
}

static bool readArgs(int argc, char *argv[], Options &opt) {
    for (int i = 2; i < argc; i += 2) {
        std::string flag = argv[i];
        if (i + 1 >= argc || argv[i + 1][0] == '\0')
            return false;
        std::string value = argv[i + 1];

        if (flag == "-level")
            opt.level = upper(value);
        else if (flag == "-find")
            opt.key = value;
        else if (flag == "-from" && validDate(value))
            opt.from = value;
        else if (flag == "-to" && validDate(value))
            opt.to = value;
        else if (flag == "-save")
            opt.save = value;
        else
            return false;
    }

    return opt.level.empty() || opt.level == "ERROR" ||
           opt.level == "WARNING" || opt.level == "INFO";
}

int main(int argc, char *argv[]) {
    std::string path;
    Options opt;

    if (argc > 1) {
        path = argv[1];
        if (!readArgs(argc, argv, opt)) {
            usage();
            return 1;
        }
    } else {
        std::cout << "Log file: ";
        std::getline(std::cin, path);
    }

    Stats s;
    if (!readLog(path, opt, s)) {
        std::cerr << "Could not open " << path << "\n";
        return 1;
    }

    printReport(std::cout, s, opt);

    if (!opt.save.empty()) {
        std::error_code ec;
        if (std::filesystem::equivalent(path, opt.save, ec)) {
            std::cerr << "Report file cannot be the log file\n";
            return 1;
        }

        std::ofstream out(opt.save);
        printReport(out, s, opt);
        out.close();

        if (!out) {
            std::cerr << "Could not save " << opt.save << "\n";
            return 1;
        }
        std::cout << "\nSaved to " << opt.save << "\n";
    }

    return 0;
}
