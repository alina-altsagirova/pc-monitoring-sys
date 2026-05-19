#ifndef MONITORING_H
#define MONITORING_H

#include <iostream>
#include <thread>
#include <fstream>
#include <chrono>
#include <cstdlib>
#include "nlohmann/json.hpp"
#include "statgrab.h"
#include "crow_all.h"
#include <unordered_set>
class PCMonitoring {
    public:
        int run();
    private:
        std::string collect_data();
        std::string data;
};

#endif