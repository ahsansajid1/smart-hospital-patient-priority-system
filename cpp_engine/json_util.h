#ifndef JSON_UTIL_H
#define JSON_UTIL_H

#include "Patient.h"
#include <vector>
#include <string>

using namespace std;

namespace json_util {
    // Function to serialize a vector of Patient objects into a JSON array string
    string serialize_patients(const vector<Patient>& patients);

    // Function to parse a JSON array string into a vector of Patient objects
    vector<Patient> parse_patients(const string& json_data);
}

#endif // JSON_UTIL_H
