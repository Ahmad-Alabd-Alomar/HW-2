//
// Created by aldin on 21/04/2025.
//

#ifndef PROCESS_H
#define PROCESS_H
#include <string>
#include <functional>

struct Process {
    std::string id;
    int burst_time;
    int remaining_time;

    Process() = default;

    // Existing 2-arg constructor
    Process(const std::string& id_, int burst_time_)
        : id(id_), burst_time(burst_time_), remaining_time(burst_time_) {}

    // New 3-arg constructor to satisfy the tests
    Process(const std::string& id_, int burst_time_, int remaining_time_)
        : id(id_), burst_time(burst_time_), remaining_time(remaining_time_) {}
};


#endif //PROCESS_H
