#include <iostream>
#include <fstream>      // file input/output operations
#include <ctime>        // time-related functions and types
#include <cstdlib>      // rand(), srand()
#include <iomanip>      // for setw()
#include <filesystem>   // C++17+ for file size

namespace fs = std::filesystem;

struct BinaryJournal {
    int code;           // random code 1000–9999
    double measurement; // random measurement 0.0–500.0
    char category;      // 'A', 'B', 'C', 'D'
    bool isValid;       // true/false random flag
};

int main() {
    srand(time(nullptr));

    // ----- WRITING -----
    const int n = 10;
    std::fstream file("binJournal.bin", std::ios::out | std::ios::binary);
    if (file) {
        for (int i = 1; i <= n; i++) {
            BinaryJournal j;
            j.code = 1000 + (rand() % 9000);   // 1000–9999
            j.measurement = (rand() % 50000) / 100.0; // 0.00 – 499.99
            j.category = "ABCD"[rand() % 4];
            j.isValid = (rand() % 2) == 1;

            file.write(reinterpret_cast<const char*>(&j), sizeof(BinaryJournal));
        }
        file.close();
        std::cout << "Successfully wrote " << n << " records\n\n";
    }
    else std::cout << "Error opening file for writing\n";

    // ----- READING -----
    std::fstream fin("binJournal.bin", std::ios::in | std::ios::binary);
    if (!fin) {
        std::cout << "Error opening file for reading\n";
        return 1;
    }

    // header (updated column names)
    std::cout << std::left
        << std::setw(10) << "Code"
        << std::setw(15) << "Measurement"
        << std::setw(10) << "Category"
        << std::setw(8) << "Valid"
        << "\n";
    std::cout << std::string(43, '-') << "\n";

    for (int i = 1; i <= n; i++) {
        BinaryJournal j;
        fin.read(reinterpret_cast<char*>(&j), sizeof(BinaryJournal));

        std::cout << std::left
            << std::setw(10) << j.code
            << std::setw(15) << std::fixed << std::setprecision(2) << j.measurement
            << std::setw(10) << j.category
            << std::setw(8) << (j.isValid ? "true" : "false")
            << "\n";
    }

    fin.close();

    // ----- FILE SIZE -----
    std::string filePath = "binJournal.bin";
    auto size = fs::file_size(filePath);
    std::cout << "\nThe file size is " << size << " bytes" << std::endl;

    return 0;
}