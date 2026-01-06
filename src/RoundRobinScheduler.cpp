//
// Created by aldin on 21/04/2025.
//

#include "../include/RoundRobinScheduler.h"
#include <iostream>
#include <algorithm>

/**
 * Constructor: sets quantum and initializes the ProcessQueue.
 */
RoundRobinScheduler::RoundRobinScheduler(const int quantum)
    : quantum(quantum), total_time(0)
{
    processes = new ProcessQueue();
}

/**
 * Destructor: cleans up the ProcessQueue.
 */
RoundRobinScheduler::~RoundRobinScheduler() {
    delete processes;
}

/**
 * Adds a new process to the queue.
 */
void RoundRobinScheduler::add_process(const std::string &id, const int burst_time) const {
    processes->enqueue(Process(id, burst_time));
}

/**
 * Updates the time quantum.
 */
void RoundRobinScheduler::set_quantum(const int _quantum) {
    quantum = _quantum;
}

/**
 * Returns the total time spent executing all processes.
 */
int RoundRobinScheduler::get_total_time() const {
    return total_time;
}

/**
 * Runs the Round Robin scheduling algorithm and prints execution steps.
 */
void RoundRobinScheduler::run() {
    total_time = 0;

    while (!processes->is_empty()) {
        Process p = processes->dequeue();

        int exec = std::min(quantum, p.remaining_time);
        p.remaining_time -= exec;
        total_time += exec;

        // EXACT output format required by tests (no leading spaces)
        std::cout << "Process " << p.id
                  << " executed for " << exec
                  << " units. Remaining: " << p.remaining_time << std::endl;

        if (p.remaining_time > 0) {
            processes->enqueue(p);
        }
    }

    std::cout << "All processes completed. Total time: " << total_time << std::endl;
}
