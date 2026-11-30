#include "log.h"

#include <iostream>

int main(int argc, char *argv[]) {
    std::string path;

    if (argc > 1) {
        path = argv[1];
    } else {
        std::cout << "Log file: ";
        std::getline(std::cin, path);
    }

    Stats s;
    if (!readLog(path, s)) {
        std::cerr << "Could not open " << path << "\n";
        return 1;
    }

    printReport(s);
    return 0;
}
