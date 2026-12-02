#ifndef APP_H
#define APP_H

#include "log.h"

bool setOption(Options &opt, const std::string &flag, const std::string &value);
bool run(const std::vector<std::string> &files, const Options &opt);

#endif
