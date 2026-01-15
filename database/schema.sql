-- Smart Hospital Patient Priority Management System (Relational Design)

CREATE DATABASE IF NOT EXISTS hospital;
USE hospital;

-- The Lookup Table

CREATE TABLE IF NOT EXISTS diseases (
    disease_id INT AUTO_INCREMENT PRIMARY KEY,
    disease_name VARCHAR(255) NOT NULL UNIQUE,
    default_severity INT NOT NULL
);

CREATE TABLE IF NOT EXISTS patients (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    age INT NOT NULL,
  
    disease_id INT NOT NULL,
    severity INT NOT NULL,          
    arrival_time BIGINT NOT NULL,   
    computed_priority INT DEFAULT 0, 
    status VARCHAR(50) NOT NULL DEFAULT 'Waiting', 

    -- Foreign Key relationship
    FOREIGN KEY (disease_id) REFERENCES diseases(disease_id)
        ON DELETE RESTRICT ON UPDATE CASCADE,

    CHECK (severity BETWEEN 1 AND 10)
);

--  we create an index for speed on the priority-determining columns

CREATE INDEX idx_priority ON patients (status, severity DESC, arrival_time ASC);

INSERT INTO diseases (disease_name, default_severity) VALUES
('Flu', 4),
('Heart Attack', 10),
('Broken Arm', 7),
('Migraine', 3),
('Pneumonia', 8),
('Fever', 2);


--  We use the disease_id (1, 2, 3, 4, 5) instead of the name

INSERT INTO patients (name, age, disease_id, severity, arrival_time, status) VALUES
('Alice Smith', 35, 1, 4, 1678886400000, 'Waiting'), 
('Bob Johnson', 62, 2, 10, 1678886460000, 'Waiting'), 
('Charlie Brown', 12, 3, 7, 1678886520000, 'Waiting'), 
('Diana Prince', 28, 4, 3, 1678886580000, 'Waiting'), 
('Eve Adams', 77, 5, 8, 1678886640000, 'Waiting'); 
