import os
import json
import subprocess
import time
from flask import Flask, request, jsonify, send_from_directory
import mysql.connector
from mysql.connector import pooling
from db_config import DB_CONFIG, CPP_ENGINE_PATH

# --- Flask App Setup ---
app = Flask(__name__, static_folder='../frontend', static_url_path='/')

# --- Database Connection Pooling ---
try:
    db_pool = mysql.connector.pooling.MySQLConnectionPool(
        pool_name="hospital_pool",
        pool_size=5,
        **DB_CONFIG
    )
    print("Database connection pool created successfully.")
except mysql.connector.Error as err:
    print(f"Error creating connection pool: {err}")
    # Exit or handle error appropriately

def get_db_connection():
    """Retrieves a connection from the pool."""
    try:
        return db_pool.get_connection()
    except mysql.connector.Error as err:
        print(f"Error getting connection from pool: {err}")
        return None

# --- Utility Functions ---

def run_cpp_engine(patients_data):
    """
    Runs the C++ engine as a subprocess, passing patient data via stdin
    and receiving the sorted list via stdout.
    """
    try:
        # Convert the list of patient dictionaries to a JSON string
        json_input = json.dumps(patients_data)

        # Execute the C++ engine
        # The input is passed to stdin, and the output is captured from stdout
        # The input is passed to stdin, and the output is captured from stdout
        result = subprocess.run(
            [CPP_ENGINE_PATH],
            input=json_input, # <--- FIXED: Passing the string directly
            capture_output=True,
            text=True,
            check=True,
            timeout=5 # Timeout for safety
        )

        # The C++ engine outputs the sorted JSON array to stdout
        json_output = result.stdout.strip()
        
        # Parse the JSON output back into a Python list
        sorted_patients = json.loads(json_output)
        return sorted_patients

    except subprocess.CalledProcessError as e:
        print(f"C++ Engine Error (Return Code {e.returncode}): {e.stderr}")
        return None
    except FileNotFoundError:
        print(f"Error: C++ engine not found at {CPP_ENGINE_PATH}. Did you compile it?")
        return None
    except json.JSONDecodeError:
        print(f"Error: Failed to decode JSON from C++ engine output: {json_output}")
        return None
    except Exception as e:
        print(f"An unexpected error occurred while running C++ engine: {e}")
        return None

def fetch_all_patients():
    """Fetches all patients from the database."""
    conn = get_db_connection()
    if not conn:
        return None
    
    cursor = conn.cursor(dictionary=True)
    try:
        cursor.execute("""
            SELECT 
            p.id, p.name, p.age, d.disease_name AS disease, 
            p.severity, p.arrival_time, p.computed_priority, p.status 
            FROM patients p
            JOIN diseases d ON p.disease_id = d.disease_id
        """)

        patients = cursor.fetchall()
        return patients
    except mysql.connector.Error as err:
        print(f"Database error: {err}")
        return None
    finally:
        cursor.close()
        conn.close()

def update_patient_priority(patient_id, priority):
    """Updates the computed_priority for a single patient."""
    conn = get_db_connection()
    if not conn:
        return False
    
    cursor = conn.cursor()
    try:
        cursor.execute("UPDATE patients SET computed_priority = %s WHERE id = %s", (priority, patient_id))
        conn.commit()
        return True
    except mysql.connector.Error as err:
        print(f"Database error: {err}")
        conn.rollback()
        return False
    finally:
        cursor.close()
        conn.close()

# --- API Routes ---

@app.route('/')
def index():
    """Serves the main HTML file."""
    return send_from_directory(app.static_folder, 'index.html')

@app.route('/api/patients', methods=['GET'])
def get_patients():
    """Fetches all patients and returns them."""
    patients = fetch_all_patients()
    if patients is None:
        return jsonify({"error": "Could not connect to database or fetch patients"}), 500
    
    return jsonify(patients)

@app.route('/api/patients', methods=['POST'])
def add_patient():
    """Adds a new patient to the database."""
    data = request.get_json()
    if not data or 'name' not in data or 'severity' not in data or 'disease' not in data:
        return jsonify({"error": "Missing required fields"}), 400

    name = data['name']
    age = data.get('age', 0)
    disease_name = data['disease'] # We get the name from the frontend
    severity = data['severity']
    arrival_time = int(time.time() * 1000) 
    status = data.get('status', 'Waiting')

    conn = get_db_connection()
    if not conn:
        return jsonify({"error": "Database connection failed"}), 500
    
    cursor = conn.cursor()
    try:
        # 1. Find the disease_id based on the disease_name
        cursor.execute("SELECT disease_id FROM diseases WHERE disease_name = %s", (disease_name,))
        disease_result = cursor.fetchone()
        
        if not disease_result:
            # If the disease doesn't exist, insert it first (using default severity 1)
            cursor.execute("INSERT INTO diseases (disease_name, default_severity) VALUES (%s, 1)", (disease_name,))
            conn.commit()
            disease_id = cursor.lastrowid
        else:
            disease_id = disease_result[0]

        # 2. Insert the patient using the found disease_id
        sql = "INSERT INTO patients (name, age, disease_id, severity, arrival_time, status) VALUES (%s, %s, %s, %s, %s, %s)"
        cursor.execute(sql, (name, age, disease_id, severity, arrival_time, status))
        conn.commit()
        new_id = cursor.lastrowid
        return jsonify({"message": "Patient added successfully", "id": new_id}), 201
    except mysql.connector.Error as err:
        print(f"Database error: {err}")
        conn.rollback()
        return jsonify({"error": f"Database error: {err}"}), 500
    finally:
        cursor.close()
        conn.close()


@app.route('/api/patients/<int:patient_id>', methods=['PUT'])
def update_patient_severity(patient_id):
    """Updates the severity of an existing patient."""
    data = request.get_json()
    new_severity = data.get('severity')
    
    if new_severity is None or not (1 <= new_severity <= 10):
        return jsonify({"error": "Invalid severity value (must be 1-10)"}), 400

    conn = get_db_connection()
    if not conn:
        return jsonify({"error": "Database connection failed"}), 500
    
    cursor = conn.cursor()
    try:
        sql = "UPDATE patients SET severity = %s WHERE id = %s"
        cursor.execute(sql, (new_severity, patient_id))
        conn.commit()
        if cursor.rowcount == 0:
            return jsonify({"error": "Patient not found"}), 404
        return jsonify({"message": "Severity updated successfully"}), 200
    except mysql.connector.Error as err:
        print(f"Database error: {err}")
        conn.rollback()
        return jsonify({"error": f"Database error: {err}"}), 500
    finally:
        cursor.close()
        conn.close()

@app.route('/api/patients/<int:patient_id>', methods=['DELETE'])
def delete_patient(patient_id):
    """Deletes a patient from the database."""
    conn = get_db_connection()
    if not conn:
        return jsonify({"error": "Database connection failed"}), 500
    
    cursor = conn.cursor()
    try:
        sql = "DELETE FROM patients WHERE id = %s"
        cursor.execute(sql, (patient_id,))
        conn.commit()
        if cursor.rowcount == 0:
            return jsonify({"error": "Patient not found"}), 404
        return jsonify({"message": "Patient deleted successfully"}), 200
    except mysql.connector.Error as err:
        print(f"Database error: {err}")
        conn.rollback()
        return jsonify({"error": f"Database error: {err}"}), 500
    finally:
        cursor.close()
        conn.close()

@app.route('/api/compute_priorities', methods=['POST'])
def compute_priorities():
    """
    Fetches all patients, runs the C++ engine for priority computation,
    and updates the database with the new computed priorities.
    """
    # 1. Fetch all patients from the database
    patients_data = fetch_all_patients()
    if patients_data is None:
        return jsonify({"error": "Failed to fetch patient data from database"}), 500

    # 2. Run the C++ engine
    sorted_patients = run_cpp_engine(patients_data)
    if sorted_patients is None:
        return jsonify({"error": "Failed to run C++ priority engine"}), 500

    # 3. Update the database with the new computed priorities
    success_count = 0
    for patient in sorted_patients:
        if update_patient_priority(patient['id'], patient['computed_priority']):
            success_count += 1
    
    if success_count == len(sorted_patients):
        return jsonify({"message": f"Priorities computed and updated for {success_count} patients."}), 200
    else:
        return jsonify({"message": f"Priorities computed, but failed to update all patients. Updated {success_count}/{len(sorted_patients)}."}), 500

@app.route('/api/next_patient', methods=['POST'])
def get_next_patient():
    """
    Computes priorities, finds the highest priority patient, and marks them as 'Treated'.
    """
    # 1. Compute priorities first to ensure the list is up-to-date
    compute_result = compute_priorities()
    if compute_result[1] != 200:
        return compute_result

    # 2. Fetch the newly sorted list (highest priority is rank 1)
    patients = fetch_all_patients()
    if patients is None:
        return jsonify({"error": "Failed to fetch patient data after computation"}), 500

    # Find the patient with computed_priority = 1 and status = 'Waiting'
    next_patient = next((p for p in patients if p['computed_priority'] == 1 and p['status'] == 'Waiting'), None)

    if not next_patient:
        return jsonify({"message": "No waiting patients found."}), 200

    # 3. Mark the patient as 'Treated'
    conn = get_db_connection()
    if not conn:
        return jsonify({"error": "Database connection failed"}), 500
    
    cursor = conn.cursor()
    try:
        sql = "UPDATE patients SET status = 'Treated' WHERE id = %s"
        cursor.execute(sql, (next_patient['id'],))
        conn.commit()
        next_patient['status'] = 'Treated' # Update the returned object
        return jsonify({"message": "Next patient retrieved and marked as treated", "patient": next_patient}), 200
    except mysql.connector.Error as err:
        print(f"Database error: {err}")
        conn.rollback()
        return jsonify({"error": f"Database error: {err}"}), 500
    finally:
        cursor.close()
        conn.close()

# --- Run App ---
if __name__ == '__main__':
    # Ensure the C++ engine is compiled before running the app
    if not os.path.exists(CPP_ENGINE_PATH):
        print("WARNING: C++ engine not compiled. Please run ./cpp_engine/build.sh first.")
    
    # Run on all interfaces (0.0.0.0) and a standard port (5000)
    app.run(host='0.0.0.0', port=5000, debug=True)
