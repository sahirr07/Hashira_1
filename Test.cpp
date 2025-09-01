#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include "/Users/sahirkhan/Desktop/DSA/Sorting /Hashira /json.hpp"  

using json = nlohmann::json;

// Convert single character to integer value
int charToVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'z') return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    return -1;
}

// Convert string in given base to decimal (__int128 for safety)
__int128 toDecimal(const std::string &s, int base) {
    __int128 value = 0;
    for (char c : s) {
        int digit = charToVal(c);
        if (digit >= base || digit < 0) {
            std::cerr << "Invalid digit " << c << " for base " << base << "\n";
            exit(1);
        }
        value = value * base + digit;
    }
    return value;
}

// Convert __int128 to string for output
std::string int128ToString(__int128 x) {
    if (x == 0) return "0";
    std::string s;
    bool neg = false;
    if (x < 0) {
        neg = true;
        x = -x;
    }
    while (x > 0) {
        int digit = x % 10;
        s.push_back('0' + digit);
        x /= 10;
    }
    if (neg) s.push_back('-');
    std::reverse(s.begin(), s.end());
    return s;
}

// Function to process one JSON testcase and print polynomial
void processTestcase(const std::string &filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cerr << "Error: Cannot open file " << filename << "\n";
        return;
    }

    json j;
    inFile >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];
    int m = k - 1; // degree of polynomial

    // Collect roots
    std::vector<__int128> roots;
    for (int i = 1; i <= n; i++) {
        int base = std::stoi(j[std::to_string(i)]["base"].get<std::string>());
        std::string val = j[std::to_string(i)]["value"];
        roots.push_back(toDecimal(val, base));
    }

    // Use first m roots
    std::vector<__int128> chosen(roots.begin(), roots.begin() + m);

    // Build polynomial coefficients
    std::vector<__int128> coeff = {1};
    for (__int128 r : chosen) {
        std::vector<__int128> newCoeff(coeff.size() + 1, 0);
        for (size_t i = 0; i < coeff.size(); i++) {
            newCoeff[i]     -= coeff[i] * r;
            newCoeff[i + 1] += coeff[i];
        }
        coeff = newCoeff;
    }

    std::cout << "===== " << filename << " =====\n";
    std::cout << "Polynomial of degree " << m << ":\n";
    for (size_t i = 0; i < coeff.size(); i++) {
        std::cout << "a" << i << " = " << int128ToString(coeff[i]) << "\n";
    }
    std::cout << "\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " Testcase1.json Testcase2.json ...\n";
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        processTestcase(argv[i]);
    }

    return 0;
}