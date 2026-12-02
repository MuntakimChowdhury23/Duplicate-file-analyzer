#include "menu.h"
#include "app.h"

#include <iostream>

static std::string ask(const std::string &prompt) {
    std::cout << prompt;
    std::string text;
    if (!std::getline(std::cin, text))
        return "";

    size_t start = text.find_first_not_of(" \t\r");
    if (start == std::string::npos)
        return "";
    size_t end = text.find_last_not_of(" \t\r");
    return text.substr(start, end - start + 1);
}

static void change(Options &opt, std::string &field, const std::string &flag, const std::string &prompt) {
    std::string value = ask(prompt + " (blank to clear): ");
    if (value.empty())
        field.clear();
    else if (!setOption(opt, flag, value))
        std::cout << "Invalid value\n";
}

static void pickFiles(std::vector<std::string> &files) {
    files.clear();
    std::cout << "Enter one file per line, blank to finish\n";

    std::string path = ask("File: ");
    while (!path.empty()) {
        if (path.size() > 1 && path.front() == path.back() &&
            (path.front() == '"' || path.front() == '\''))
            path = path.substr(1, path.size() - 2);
        files.push_back(path);
        path = ask("File: ");
    }
}

static std::string show(const std::string &value) {
    return value.empty() ? "none" : value;
}

static void printMenu(const std::vector<std::string> &files, const Options &opt) {
    std::cout << "\n===== Log Analyzer =====\n";
    std::cout << "1. Log files   [" << files.size() << " selected]\n";
    std::cout << "2. Level       [" << show(opt.level) << "]\n";
    std::cout << "3. Keyword     [" << show(opt.key) << "]\n";
    std::cout << "4. Start date  [" << show(opt.from) << "]\n";
    std::cout << "5. End date    [" << show(opt.to) << "]\n";
    std::cout << "6. Top count   [" << opt.top << "]\n";
    std::cout << "7. Save file   [" << show(opt.save) << "]\n";
    std::cout << "8. Run report\n";
    std::cout << "0. Quit\n";
}

void runMenu() {
    std::vector<std::string> files;
    Options opt;

    while (std::cin) {
        printMenu(files, opt);
        std::string choice = ask("Choice: ");

        if (!std::cin || choice == "0")
            break;

        if (choice == "1") {
            pickFiles(files);
        } else if (choice == "2") {
            change(opt, opt.level, "-level", "Level");
        } else if (choice == "3") {
            change(opt, opt.key, "-find", "Keyword");
        } else if (choice == "4") {
            change(opt, opt.from, "-from", "Start date YYYY-MM-DD");
        } else if (choice == "5") {
            change(opt, opt.to, "-to", "End date YYYY-MM-DD");
        } else if (choice == "6") {
            std::string value = ask("How many top events: ");
            if (!setOption(opt, "-top", value))
                std::cout << "Invalid value\n";
        } else if (choice == "7") {
            change(opt, opt.save, "-save", "Report file");
        } else if (choice == "8") {
            if (files.empty())
                std::cout << "Pick a log file first\n";
            else
                run(files, opt);
        } else {
            std::cout << "Invalid choice\n";
        }
    }
}
