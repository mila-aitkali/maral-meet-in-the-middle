#include <iostream>
#include <iomanip>
#include "src/meet.hpp"

using namespace std;

int main() {
    string filename;
    int* data = nullptr;
    int count = 0;

    cout << "Enter the filename: ";
    cin >> filename;

    if (!readData(filename, data, count)) {
        cerr << "Error: Could not read data from file." << endl;
        return 1;
    }

    double median = findMedian(data, count);

    cout << "The median of the dataset is "
         << fixed << setprecision(1) << median << "." << endl;

    delete[] data;
    data = nullptr;

    return 0;
}
