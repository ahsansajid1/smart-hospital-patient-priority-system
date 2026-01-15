const API_BASE_URL = '/api';
const patientTableBody = document.querySelector('#patient-table tbody');
const statusMessage = document.getElementById('status-message');

// --- Utility Functions (No change) ---

function showStatus(message, type = 'success') {
    statusMessage.textContent = message;
    statusMessage.className = `status-message ${type}`;
    statusMessage.style.display = 'block';
    setTimeout(() => {
        statusMessage.style.display = 'none';
    }, 5000);
}

function showModal(id) {
    document.getElementById(id).style.display = 'block';
}

function hideModal(id) {
    document.getElementById(id).style.display = 'none';
}

// Close modals when clicking outside
window.onclick = function(event) {
    const modals = document.querySelectorAll('.modal');
    modals.forEach(modal => {
        if (event.target == modal) {
            modal.style.display = "none";
        }
    });
}

function formatArrivalTime(timestamp) {
    if (!timestamp) return 'N/A';
    // Ensure timestamp is treated as a number
    const date = new Date(parseInt(timestamp));
    return date.toLocaleString();
}

// --- API Interaction Functions (No change) ---

async function fetchPatients() {
    try {
        const response = await fetch(`${API_BASE_URL}/patients`);
        const patients = await response.json();
        if (response.ok) {
            renderPatients(patients);
        } else {
            showStatus(`Error fetching patients: ${patients.error}`, 'error');
        }
    } catch (error) {
        showStatus(`Network error: ${error.message}`, 'error');
    }
}

async function addPatient(patientData) {
    try {
        const response = await fetch(`${API_BASE_URL}/patients`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify(patientData)
        });
        const result = await response.json();
        if (response.ok) {
            showStatus(result.message);
            fetchPatients(); // Refresh list
            hideModal('add-patient-modal');
        } else {
            showStatus(`Error adding patient: ${result.error}`, 'error');
        }
    } catch (error) {
        showStatus(`Network error: ${error.message}`, 'error');
    }
}

async function updateSeverity(id, severity) {
    try {
        const response = await fetch(`${API_BASE_URL}/patients/${id}`, {
            method: 'PUT',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ severity: severity })
        });
        const result = await response.json();
        if (response.ok) {
            showStatus(result.message);
            fetchPatients(); // Refresh list
            hideModal('update-severity-modal');
        } else {
            showStatus(`Error updating severity: ${result.error}`, 'error');
        }
    } catch (error) {
        showStatus(`Network error: ${error.message}`, 'error');
    }
}

async function deletePatient(id) {
    if (!confirm(`Are you sure you want to delete patient ID ${id}?`)) return;

    try {
        const response = await fetch(`${API_BASE_URL}/patients/${id}`, {
            method: 'DELETE'
        });
        const result = await response.json();
        if (response.ok) {
            showStatus(result.message);
            fetchPatients(); // Refresh list
        } else {
            showStatus(`Error deleting patient: ${result.error}`, 'error');
        }
    } catch (error) {
        showStatus(`Network error: ${error.message}`, 'error');
    }
}

async function computePriorities() {
    try {
        const response = await fetch(`${API_BASE_URL}/compute_priorities`, {
            method: 'POST'
        });
        const result = await response.json();
        if (response.ok) {
            showStatus(result.message);
            fetchPatients(); // Refresh list with new priorities
        } else {
            showStatus(`Error computing priorities: ${result.error}`, 'error');
        }
    } catch (error) {
        showStatus(`Network error: ${error.message}`, 'error');
    }
}

async function getNextPatient() {
    try {
        const response = await fetch(`${API_BASE_URL}/next_patient`, {
            method: 'POST'
        });
        const result = await response.json();
        if (response.ok) {
            if (result.patient) {
                showStatus(`Next patient to be treated: ${result.patient.name} (ID: ${result.patient.id}). Status updated to 'Treated'.`);
            } else {
                showStatus(result.message); // "No waiting patients found."
            }
            fetchPatients(); // Refresh list
        } else {
            showStatus(`Error getting next patient: ${result.error}`, 'error');
        }
    } catch (error) {
        showStatus(`Network error: ${error.message}`, 'error');
    }
}

// --- Rendering Function (Updated for new CSS classes) ---

function renderPatients(patients) {
    patientTableBody.innerHTML = ''; // Clear existing rows

    // Sort by computed_priority (1 is highest)
    patients.sort((a, b) => {
        // Treated patients go to the bottom, sorted by ID
        if (a.status === 'Waiting' && b.status !== 'Waiting') return -1;
        if (a.status !== 'Waiting' && b.status === 'Waiting') return 1;
        if (a.status !== 'Waiting' && b.status !== 'Waiting') return a.id - b.id; 
        
        // Waiting patients sorted by priority
        return a.computed_priority - b.computed_priority;
    });

    patients.forEach(patient => {
        const row = patientTableBody.insertRow();
        
        // Priority Cell Styling
        let priorityClass = '';
        let priorityText = patient.computed_priority > 0 ? patient.computed_priority : 'N/A';

        if (patient.status === 'Waiting') {
            if (patient.computed_priority === 1) priorityClass = 'priority-1';
            else if (patient.computed_priority === 2) priorityClass = 'priority-2';
            else if (patient.computed_priority === 3) priorityClass = 'priority-3';
            else if (patient.computed_priority > 3) priorityClass = 'priority-4';
        }

        // Priority
        const priorityCell = row.insertCell();
        priorityCell.innerHTML = `<span class="priority-cell ${priorityClass}">${priorityText}</span>`;

        // Data Cells
        row.insertCell().textContent = patient.id;
        row.insertCell().textContent = patient.name;
        row.insertCell().textContent = patient.age;
        row.insertCell().textContent = patient.disease;
        row.insertCell().textContent = patient.severity;
        row.insertCell().textContent = formatArrivalTime(patient.arrival_time);
        
        // Status Cell Styling
        const statusCell = row.insertCell();
        statusCell.innerHTML = `<span class="status-${patient.status}">${patient.status}</span>`;

        // Actions Cell
        const actionsCell = row.insertCell();
        
        // Update Severity Button
        const updateBtn = document.createElement('button');
        updateBtn.textContent = 'Update Severity';
        updateBtn.className = 'btn btn-secondary action-btn';
        updateBtn.onclick = () => {
            document.getElementById('update-patient-id').value = patient.id;
            document.getElementById('display-patient-id').textContent = patient.id;
            document.getElementById('new-severity').value = patient.severity;
            showModal('update-severity-modal');
        };
        actionsCell.appendChild(updateBtn);

        // Delete Button
        const deleteBtn = document.createElement('button');
        deleteBtn.textContent = 'Delete';
        deleteBtn.className = 'btn btn-danger action-btn';
        deleteBtn.onclick = () => deletePatient(patient.id);
        actionsCell.appendChild(deleteBtn);
    });
}

// --- Event Listeners (No change) ---

document.getElementById('add-patient-form').addEventListener('submit', function(e) {
    e.preventDefault();
    const name = document.getElementById('name').value;
    const age = parseInt(document.getElementById('age').value);
    const disease = document.getElementById('disease').value;
    const severity = parseInt(document.getElementById('severity').value);

    if (severity < 1 || severity > 10) {
        showStatus('Severity must be between 1 and 10.', 'error');
        return;
    }

    addPatient({ name, age, disease, severity });
    this.reset();
});

document.getElementById('update-severity-form').addEventListener('submit', function(e) {
    e.preventDefault();
    const id = parseInt(document.getElementById('update-patient-id').value);
    const newSeverity = parseInt(document.getElementById('new-severity').value);

    if (newSeverity < 1 || newSeverity > 10) {
        showStatus('Severity must be between 1 and 10.', 'error');
        return;
    }

    updateSeverity(id, newSeverity);
    this.reset();
});

// --- Initialization (No change) ---
document.addEventListener('DOMContentLoaded', () => {
    fetchPatients();
});
