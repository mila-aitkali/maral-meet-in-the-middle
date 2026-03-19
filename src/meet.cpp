#include "meet.hpp"
#include <fstream>
#include <iostream>
#include <cstdlib>

using namespace std;

bool readData(const string& filename, int*& data, int& count) {
    ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        return false;
    }

    string line;
    if (!getline(inputFile, line)) {
        return false;
    }

    inputFile.close();

    if (line.empty()) {
        return false;
    }

    // Count the number of values
    count = 1;
    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] == ',') {
            count++;
        }
    }

    // Allocate memory dynamically
    data = new(nothrow) int[count];
    if (data == nullptr) {
        cerr << "Error: Memory allocation failed." << endl;
        return false;
    }

    // Parse the CSV values
    string current = "";
    int index = 0;

    for (size_t i = 0; i < line.length(); i++) {
        if (line[i] == ',') {
            data[index] = atoi(current.c_str());
            index++;
            current = "";
        } else {
            current += line[i];
        }
    }

    // Store the last value
    if (!current.empty()) {
        data[index] = atoi(current.c_str());
        index++;
    }

    count = index;

    return count > 0;
}

double findMedian(const int data[], int count) {
    if (count % 2 == 1) {
        return data[count / 2];
    } else {
        int middle1 = data[(count / 2) - 1];
        int middle2 = data[count / 2];
        return (middle1 + middle2) / 2.0;
    }
}