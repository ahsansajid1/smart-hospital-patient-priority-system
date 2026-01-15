#ifndef HOSPITAL_SYSTEM_H
#define HOSPITAL_SYSTEM_H

#include "Patient.h"
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

// Forward declaration for JSON parsing/serialization utility
namespace json_util {
    string serialize_patients(const vector<Patient>& patients);
    vector<Patient> parse_patients(const string& json_data);
}

class HospitalSystem {
private:
    // Priority Queue / Max Heap: Stores patients for priority management
    priority_queue<Patient, vector<Patient>, PatientComparator> priority_queue_;

    // Hash Map (unordered_map): Stores all patients for O(1) search/update by ID
    unordered_map<int, Patient> patient_map_;

    // Simple vector to hold all patients for reporting/serialization
    vector<Patient> all_patients_;

    // Helper to update the priority queue from the map/vector
    void rebuild_priority_queue();

public:
    HospitalSystem() = default;

    // Core functionality
    void add_patient(const Patient& p);
    void update_patient(const Patient& p);
    void delete_patient(int id);
    Patient get_next_patient();
    vector<Patient> get_all_patients();
    vector<Patient> get_sorted_patients_by_priority();

    // Utility
    bool patient_exists(int id) const;
    void clear_system();
};

#endif // HOSPITAL_SYSTEM_H
