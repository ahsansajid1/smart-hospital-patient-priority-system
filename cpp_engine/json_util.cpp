#include "json_util.h"
#include <sstream>
#include <iostream>
#include <algorithm>

using namespace std;

namespace json_util {

// Helper function to escape strings for JSON
string escape_json_string(const string& s) {
    string new_s;
    for (char c : s) {
        if (c == '"') new_s += "\\\"";
        else if (c == '\\') new_s += "\\\\";
        else if (c == '\n') new_s += "\\n";
        else if (c == '\r') new_s += "\\r";
        else if (c == '\t') new_s += "\\t";
        else new_s += c;
    }
    return new_s;
}

// Helper function to unescape strings from JSON (simplified)
string unescape_json_string(const string& s) {
    string new_s;
    for (size_t i = 0; i < s.length(); ++i) {
        if (s[i] == '\\' && i + 1 < s.length()) {
            if (s[i+1] == '"') new_s += '"';
            else if (s[i+1] == '\\') new_s += '\\';
            else if (s[i+1] == 'n') new_s += '\n';
            else if (s[i+1] == 'r') new_s += '\r';
            else if (s[i+1] == 't') new_s += '\t';
            else new_s += s[i+1]; // Handle other escaped characters simply
            i++;
        } else {
            new_s += s[i];
        }
    }
    return new_s;
}

// Basic JSON serialization for a vector of Patients
string serialize_patients(const vector<Patient>& patients) {
    stringstream ss;
    ss << "[\n";
    for (size_t i = 0; i < patients.size(); ++i) {
        const Patient& p = patients[i];
        ss << "  {\n";
        ss << "    \"id\": " << p.id << ",\n";
        ss << "    \"name\": \"" << escape_json_string(p.name) << "\",\n";
        ss << "    \"age\": " << p.age << ",\n";
        ss << "    \"disease\": \"" << escape_json_string(p.disease) << "\",\n";
        ss << "    \"severity\": " << p.severity << ",\n";
        ss << "    \"arrival_time\": " << p.arrival_time << ",\n";
        ss << "    \"computed_priority\": " << p.computed_priority << ",\n";
        ss << "    \"status\": \"" << escape_json_string(p.status) << "\"\n";
        ss << "  }";
        if (i < patients.size() - 1) {
            ss << ",\n";
        } else {
            ss << "\n";
        }
    }
    ss << "]";
    return ss.str();
}

// Basic JSON parsing for a vector of Patients (simplified, assumes clean input)
vector<Patient> parse_patients(const string& json_data) {
    vector<Patient> patients;
    // This is a very basic, non-robust parser. In a real-world scenario, a library is mandatory.
    // We will rely on the Python side to provide a clean, predictable JSON array of objects.

    // Find all patient objects (simplistic approach)
    size_t pos = json_data.find('{');
    while (pos != string::npos) {
        size_t end_pos = json_data.find('}', pos);
        if (end_pos == string::npos) break;

        string patient_str = json_data.substr(pos, end_pos - pos + 1);

        // Extract fields (very fragile, but avoids external library)
        int id = 0, age = 0, severity = 0, computed_priority = 0;
        long long arrival_time = 0;
        string name, disease, status;

        auto extract_int = [&](const string& key) -> int {
            size_t k_pos = patient_str.find("\"" + key + "\":");
            if (k_pos == string::npos) return 0;
            k_pos += key.length() + 3;
            size_t val_end = patient_str.find_first_of(",}", k_pos);
            try {
                return stoi(patient_str.substr(k_pos, val_end - k_pos));
            } catch (...) { return 0; }
        };

        auto extract_long = [&](const string& key) -> long long {
            size_t k_pos = patient_str.find("\"" + key + "\":");
            if (k_pos == string::npos) return 0;
            k_pos += key.length() + 3;
            size_t val_end = patient_str.find_first_of(",}", k_pos);
            try {
                return stoll(patient_str.substr(k_pos, val_end - k_pos));
            } catch (...) { return 0; }
        };

        auto extract_string = [&](const string& key) -> string {
            size_t k_pos = patient_str.find("\"" + key + "\":");
            if (k_pos == string::npos) return "";
            k_pos += key.length() + 3;
            size_t start_quote = patient_str.find('"', k_pos);
            if (start_quote == string::npos) return "";
            size_t end_quote = patient_str.find('"', start_quote + 1);
            if (end_quote == string::npos) return "";
            return unescape_json_string(patient_str.substr(start_quote + 1, end_quote - start_quote - 1));
        };

        id = extract_int("id");
        name = extract_string("name");
        age = extract_int("age");
        disease = extract_string("disease");
        severity = extract_int("severity");
        arrival_time = extract_long("arrival_time");
        status = extract_string("status");
        computed_priority = extract_int("computed_priority"); // Read if present, otherwise 0

        if (id != 0) {
            Patient p(id, name, age, disease, severity, arrival_time, status);
            p.computed_priority = computed_priority;
            patients.push_back(p);
        }

        pos = json_data.find('{', end_pos);
    }

    return patients;
}

} // namespace json_util
