//
// Created by aldin on 21/04/2025.
//
#include "../include/ProcessQueue.h"

#include <stdexcept>
#include <functional>

/**
 * These methods are already implemented for you; do not edit them.
 */
const Node* ProcessQueue::get_head() const {
    return head;
}

const Node* ProcessQueue::get_tail() const {
    return tail;
}

/**
 * Your implementations below this comment.
 */

void ProcessQueue::enqueue(const Process& process) {
    Node* node = new Node(process);

    if (!head) {
        // First node: points to itself
        head = tail = node;
        node->next = node;
    } else {
        tail->next = node;
        tail = node;
        tail->next = head; // maintain circular link
    }

    ++length;
}

/**
 * Removes the head process and returns it.
 */
Process ProcessQueue::dequeue() {
    if (is_empty()) {
        throw std::out_of_range("Queue is empty");
    }

    Node* removed = head;
    Process result = removed->process;

    if (head == tail) {
        // Only one element
        head = tail = nullptr;
    } else {
        head = head->next;
        tail->next = head;
    }

    delete removed;
    --length;

    return result;
}


/**
 * Returns a reference to the head process without removing it.
 */
Process& ProcessQueue::peek() const {
    if (is_empty()) {
        throw std::out_of_range("Queue is empty");
    }
    return head->process;
}


/**
 * Checks if the queue is empty.
 */
bool ProcessQueue::is_empty() const {
    return length == 0;
}

/**
 * Returns number of elements in the queue.
 */
int ProcessQueue::size() const {
    return length;
}

/**
 * Destructor: remove all nodes.
 */
ProcessQueue::~ProcessQueue() {
    while (!is_empty()) {
        dequeue();
    }
}

/**
 * Initializer list constructor.
 */
ProcessQueue::ProcessQueue(std::initializer_list<Process> queue)
    : head(nullptr), tail(nullptr), length(0)
{
    for (const auto& p : queue) {
        enqueue(p);
    }
}

/**
 * Copy constructor: deep copy of circular list.
 */
ProcessQueue::ProcessQueue(const ProcessQueue &src)
    : head(nullptr), tail(nullptr), length(0)
{
    if (src.is_empty()) {
        return;
    }

    const Node* current = src.head;
    do {
        enqueue(current->process);
        current = current->next;
    } while (current != src.head);
}

/**
 * Copy assignment operator.
 */
ProcessQueue& ProcessQueue::operator=(const ProcessQueue &src) {
    if (this == &src) return *this;

    // Clear existing queue
    while (!is_empty()) {
        dequeue();
    }

    if (src.is_empty()) {
        return *this;
    }

    const Node* current = src.head;
    do {
        enqueue(current->process);
        current = current->next;
    } while (current != src.head);

    return *this;
}

/**
 * Move constructor.
 */
ProcessQueue::ProcessQueue(ProcessQueue &&src) noexcept
    : head(src.head), tail(src.tail), length(src.length)
{
    src.head = nullptr;
    src.tail = nullptr;
    src.length = 0;
}

/**
 * Move assignment operator.
 */
ProcessQueue& ProcessQueue::operator=(ProcessQueue &&src) noexcept {
    if (this == &src) return *this;

    while (!is_empty()) {
        dequeue();
    }

    head = src.head;
    tail = src.tail;
    length = src.length;

    src.head = nullptr;
    src.tail = nullptr;
    src.length = 0;

    return *this;
}