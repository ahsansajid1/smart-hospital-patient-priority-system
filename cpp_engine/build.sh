#!/bin/bash
# Simple build script for the C++ DSA Engine

# Compiler command (using g++ for C++)
# -o cpp_engine: output executable name
# -std=c++17: use C++17 standard
# -Wall: enable all warnings
# -O2: optimization level 2
g++ -o cpp_engine main.cpp HospitalSystem.cpp json_util.cpp -std=c++17 -Wall -O2

if [ $? -eq 0 ]; then
    echo "C++ engine compiled successfully to ./cpp_engine"
else
    echo "C++ engine compilation failed"
    exit 1
fi
