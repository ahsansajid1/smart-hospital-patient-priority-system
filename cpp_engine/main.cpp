#include "HospitalSystem.h"
#include "json_util.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// The main function for the C++ DSA Engine
// It reads a JSON array of patients from stdin, processes them, and outputs a JSON array of sorted patients to stdout.
int main() {
    // Read all input from stdin (which will be the JSON data from the Python backend)
    string json_input;
    string line;
    while (getline(cin, line)) {
        json_input += line;
    }

    if (json_input.empty()) {
        // Output an empty JSON array if no input is provided
        cout << "[]" << endl;
        return 0;
    }

    // 1. Parse the JSON input into a vector of Patient objects
    vector<Patient> patients_from_db = json_util::parse_patients(json_input);

    // 2. Initialize the HospitalSystem
    HospitalSystem system;

    // 3. Add all patients to the system
    for (const auto& p : patients_from_db) {
        system.add_patient(p);
    }

    // 4. Perform the core DSA logic: get the sorted list by priority
    vector<Patient> sorted_patients = system.get_sorted_patients_by_priority();

    // 5. Serialize the result back to JSON
    string json_output = json_util::serialize_patients(sorted_patients);

    // 6. Output the JSON to stdout (to be captured by the Python backend)
    cout << json_output << endl;

    return 0;
}
