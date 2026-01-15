# Smart Hospital Patient Priority Management System

This project implements a multi-layered system for managing and prioritizing hospital patients based on their severity and arrival time. It uses a combination of C++ for high-performance Data Structures and Algorithms (DSA), a Python Flask backend for the API and database interaction, and a pure HTML/CSS/JS frontend for the user interface.

## 📘 Academic Context

This project was developed as a **final project for the Data Structures & Algorithms (DSA) course**.
It demonstrates the practical application of:
- Object-Oriented Programming (OOP)
- Priority Queues (Max Heap)
- Algorithmic problem-solving
- Integration between C++ and Python

The primary goal of this project is **learning and concept demonstration**, not production deployment.This project focuses primarily on the correct implementation and application of DSA concepts rather than UI design or production deployment.


## 1. System Overview


The system is designed to ensure that the most critical patients are seen first, while also respecting the order of arrival for patients with similar severity.

1.  **The Frontend (HTML/CSS/JS)**: This is the web interface you interact with. It allows hospital staff to **add new patients**, **update a patient's severity**, and **view the current patient list**. It communicates with the Python backend using simple web requests (`fetch()`).
2.  **The Python Backend (Flask)**: This acts as the central nervous system.
    *   It handles all web requests from the frontend (e.g., "Add Patient").
    *   It stores all patient data in the **MySQL Database**.
    *   Crucially, when the frontend requests to **Compute Priorities**, the Python backend fetches *all* waiting patient data from the database and passes it to the C++ Engine.
3.  **The C++ DSA Engine**: This is the brain of the system.
    *   It receives the patient data in JSON format from Python.
    *   It uses a **Max Heap (Priority Queue)** to instantly determine the priority of every patient. The priority is based on **Severity** (higher is better) and then **Arrival Time** (earlier is better).
    *   It returns the newly sorted list of patients (with their computed priority rank) back to the Python backend as a JSON array.
4.  **The Database (MySQL)**: This is the long-term memory. It stores all patient records and is updated by the Python backend with the new priority ranks calculated by the C++ engine.

This architecture separates the high-speed, complex priority calculation (C++) from the web and database management (Python), ensuring both performance and maintainability.

## 2. System Architecture and Folder Structure

The project follows the exact structure requested, separating concerns into four main directories:

```
smart_hospital_priority_system/
├── cpp_engine/             → C++ DSA program (priority queue)
│   ├── Patient.h
│   ├── HospitalSystem.h
│   ├── HospitalSystem.cpp
│   ├── json_util.h
│   ├── json_util.cpp
│   ├── main.cpp
│   └── build.sh            (Script to compile the C++ engine)
├── python_backend/         → Python Flask backend
│   ├── app.py              (Main Flask application and API routes)
│   ├── db_config.py        (Database configuration and C++ path)
│   └── requirements.txt    (Python dependencies)
├── frontend/               → HTML + CSS + JS interface
│   ├── index.html          (Main page)
│   ├── style.css           (Styling)
│   └── script.js           (Frontend logic using fetch() API)
├── database/               → SQL schema + DB instructions
│   └── schema.sql          (SQL script to create database and table)
└── README.md
```

## 3. Step-by-Step Setup Guide

This guide assumes you have **MySQL**, a **C++ compiler (g++)**, and **Python 3** installed on your system.

### Step 3.1: Database Setup (MySQL)

1.  **Configure Credentials**: Open `python_backend/db_config.py` and change the `password` field to your MySQL root password or a dedicated user's password.

    ```python
    DB_CONFIG = {
        'user': 'root',
        'password': 'your_mysql_password', # <-- CHANGE THIS
        # ...
    }
    ```

2.  **Run Schema Script**: Open your MySQL client (e.g., MySQL Workbench, command line) and execute the commands in `database/schema.sql`. This will create the `hospital` database and the `patients` table.

    ```bash
    # Example command line execution
    mysql -u root -p < database/schema.sql
    ```

### Step 3.2: C++ Engine Compilation

1.  **Navigate to C++ Directory**:
    ```bash
    cd smart_hospital_priority_system/cpp_engine
    ```
2.  **Compile the Engine**: Run the build script. This uses `g++` to compile the source files into an executable named `cpp_engine`.

    ```bash
    ./build.sh
    ```
    *   *Note for Windows users*: If you are using MinGW or a similar environment, this script will generate `cpp_engine.exe`. The Python backend is configured to look for the correct executable name based on the environment.

3.  **Verify**: Ensure the `cpp_engine` (or `cpp_engine.exe`) file is created in the `cpp_engine` directory.

### Step 3.3: Python Backend Setup

1.  **Navigate to Python Directory**:
    ```bash
    cd ../python_backend
    ```
2.  **Install Dependencies**: Install the required Python packages (Flask and MySQL connector).

    ```bash
    pip install -r requirements.txt
    ```

### Step 3.4: Run the Application

1.  **Start the Python Backend**: From the `python_backend` directory, run the main application file.

    ```bash
    python app.py
    ```
    The server will start, typically on `http://0.0.0.0:5000`.

2.  **Access the Frontend**: Open your web browser and navigate to the address where the server is running (e.g., `http://localhost:5000`).

## 4. Usage

1.  **Add Patient**: Use the "Add Patient" button to input patient details, including a severity score (1-10).
2.  **Compute Priorities**: Click the "Compute Priorities" button. This triggers the Python backend to fetch all patient data, send it to the C++ engine for priority calculation, and update the database with the results. The patient list on the screen will refresh with the new priority rankings.
3.  **Show Next Patient**: Click this button to find the patient with the highest priority (rank 1) and mark their status as "Treated" in the database.
4.  **Update Severity**: Use the "Update Severity" button next to a patient to change their severity score, which will affect their priority in the next computation.
5.  **View Patient List**: The table automatically displays all patients, sorted by the last computed priority (highest priority first). Treated patients are listed at the bottom.

## 📌 Notes

This project was developed for academic purposes and may be extended or refactored in future semesters as new concepts are learned.

