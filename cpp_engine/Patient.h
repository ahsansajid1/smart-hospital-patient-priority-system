#ifndef PATIENT_H
#define PATIENT_H

#include <string>
#include <iostream>
#include <chrono>

// Define the Patient structure
struct Patient {
    int id;
    std::string name;
    int age;
    std::string disease;
    int severity; // 1 (low) to 10 (high)
    long long arrival_time; // Unix timestamp for tie-breaking (Queue logic)
    int computed_priority; // Final priority score
    std::string status; // e.g., "Waiting", "Treated"

    // Constructor
    Patient(int id, const std::string& name, int age, const std::string& disease, int severity, long long arrival_time, const std::string& status)
        : id(id), name(name), age(age), disease(disease), severity(severity), arrival_time(arrival_time), computed_priority(0), status(status) {}

    // Default constructor for map usage
    Patient() : id(0), name(""), age(0), disease(""), severity(0), arrival_time(0), computed_priority(0), status("") {}
};

// Custom Comparator for the Max Heap (Priority Queue)
// The patient with the highest priority should be at the top.
// Priority is determined by:
// 1. Higher severity (Max Heap)
// 2. Earlier arrival time (Queue logic for ties - smaller arrival_time is higher priority)
struct PatientComparator {
    bool operator()(const Patient& a, const Patient& b) const {
        // 1. Compare by severity (higher severity = higher priority)
        if (a.severity != b.severity) {
            return a.severity < b.severity; // Max Heap for severity (Max Heap logic: a < b means a has lower priority)
        }
        // 2. Tie-breaker: Compare by arrival time (earlier arrival = higher priority)
        // Smaller arrival_time means it arrived earlier, so it has higher priority.
        return a.arrival_time > b.arrival_time; // Min Heap for arrival_time (Min Heap logic: a > b means a has lower priority)
    }
};

#endif // PATIENT_H
