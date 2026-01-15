#include "HospitalSystem.h"
#include "json_util.h"
#include <algorithm>
#include <iostream>

using namespace std;

// Helper to update the priority queue from the map/vector
void HospitalSystem::rebuild_priority_queue() {
    // Clear the existing priority queue
    priority_queue_ = priority_queue<Patient, vector<Patient>, PatientComparator>();

    // Re-populate the priority queue from the all_patients_ vector
    for (const auto& p : all_patients_) {
        if (p.status == "Waiting") {
            priority_queue_.push(p);
        }
    }
}

// Add a new patient
void HospitalSystem::add_patient(const Patient& p) {
    if (patient_map_.count(p.id)) {
        // Patient already exists, should not happen for a new patient
        return;
    }

    // 1. Add to map
    patient_map_[p.id] = p;

    // 2. Add to vector
    all_patients_.push_back(p);

    // 3. Add to priority queue if waiting
    if (p.status == "Waiting") {
        priority_queue_.push(p);
    }
}

// Update an existing patient's data (e.g., severity)
void HospitalSystem::update_patient(const Patient& p) {
    if (!patient_map_.count(p.id)) {
        // Patient does not exist
        return;
    }

    // 1. Update in map
    patient_map_[p.id] = p;

    // 2. Update in vector
    for (auto& patient : all_patients_) {
        if (patient.id == p.id) {
            patient = p;
            break;
        }
    }

    // 3. Rebuild priority queue to reflect the change (inefficient but simple and correct)
    rebuild_priority_queue();
}

// Delete a patient
void HospitalSystem::delete_patient(int id) {
    if (!patient_map_.count(id)) {
        return;
    }

    // 1. Remove from map
    patient_map_.erase(id);

    // 2. Remove from vector
    all_patients_.erase(
        remove_if(all_patients_.begin(), all_patients_.end(),
                  [id](const Patient& p) { return p.id == id; }),
        all_patients_.end());

    // 3. Rebuild priority queue
    rebuild_priority_queue();
}

// Get the next patient with the highest priority
Patient HospitalSystem::get_next_patient() {
    if (priority_queue_.empty()) {
        return Patient(); // Return an empty/default patient
    }

    Patient next_patient = priority_queue_.top();
    priority_queue_.pop();

    // Update the status in the map and vector (simulating treatment)
    next_patient.status = "Treated";
    update_patient(next_patient); // This will rebuild the queue, but the patient is already popped

    return next_patient;
}

// Get all patients from the vector
vector<Patient> HospitalSystem::get_all_patients() {
    return all_patients_;
}

// Get all patients sorted by the priority logic
vector<Patient> HospitalSystem::get_sorted_patients_by_priority() {
    // Create a copy of the current priority queue's underlying container
    vector<Patient> sorted_list;
    priority_queue<Patient, vector<Patient>, PatientComparator> temp_pq = priority_queue_;

    // Extract elements one by one (this is the sorting logic)
    while (!temp_pq.empty()) {
        Patient p = temp_pq.top();
        temp_pq.pop();
        sorted_list.push_back(p);
    }

    // Now, we need to add the 'Treated' patients to the end, sorted by ID for consistency
    vector<Patient> treated_patients;
    for (const auto& p : all_patients_) {
        if (p.status != "Waiting") {
            treated_patients.push_back(p);
        }
    }
    sort(treated_patients.begin(), treated_patients.end(), [](const Patient& a, const Patient& b) {
        return a.id < b.id;
    });

    sorted_list.insert(sorted_list.end(), treated_patients.begin(), treated_patients.end());

    // Assign a computed priority score for display purposes (optional, but good for reporting)
    for (size_t i = 0; i < sorted_list.size(); ++i) {
        sorted_list[i].computed_priority = i + 1; // 1 is highest priority
    }

    return sorted_list;
}

// Utility to check if a patient exists
bool HospitalSystem::patient_exists(int id) const {
    return patient_map_.count(id);
}

// Utility to clear the system
void HospitalSystem::clear_system() {
    patient_map_.clear();
    all_patients_.clear();
    priority_queue_ = priority_queue<Patient, vector<Patient>, PatientComparator>();
}
