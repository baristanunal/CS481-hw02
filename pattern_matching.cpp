/*
# CS481 Homework 2
# Author:  Barış Tan Ünal
# Date:   19/03/2024
# Desc:   
*/

#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <cstring>
#include "suffix_tree.h"
#include "suffix_array.h"

// Function to read FASTA file
std::string readFasta(const std::string& filename) {
    std::ifstream file(filename);
    std::string sequence, line;
    if (file.is_open()) {
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '>') continue;
            sequence += line;
        }
        file.close();
    }
    return sequence;
}

// Function to measure execution time
template<typename Func, typename... Args>
auto measureTime(Func func, Args&&... args) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = func(std::forward<Args>(args)...);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    return std::make_pair(result, elapsed.count());
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        std::cerr << "Usage: " << argv[0] << " -t <text.fasta> -p <patterns.fasta>\n";
        return 1;
    }

    std::string textFile, patternFile;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "-t") == 0 && i + 1 < argc)
            textFile = argv[i + 1];
        else if (std::strcmp(argv[i], "-p") == 0 && i + 1 < argc)
            patternFile = argv[i + 1];
    }

    // Read text and patterns
    std::string text = readFasta(textFile);
    std::ifstream patterns(patternFile);
    std::vector<std::string> patternList;
    std::string pattern;
    while (std::getline(patterns, pattern)) {
        patternList.push_back(pattern);
    }
    patterns.close();

    // Suffix Tree
    SuffixTree suffixTree(text);
    std::ofstream outFile("hw2.out");
    outFile << "Suffix Tree:\n";
    for (const auto& pattern : patternList) {
        auto [result, timeTaken] = measureTime([&]() {
            return suffixTree.countOccurrences(pattern);
        });
        outFile << "time (1): " << (result > 0 ? "yes" : "no") << "\n";

        auto [count, timeTaken2] = measureTime([&]() {
            return suffixTree.countOccurrences(pattern);
        });
        outFile << "time (2): " << count << "\n";

        auto [positions, timeTaken3] = measureTime([&]() {
            return suffixTree.findOccurrences(pattern);
        });
        outFile << "time (3): ";
        for (int pos : positions) {
            outFile << pos << " ";
        }
        outFile << "\n";

        outFile << "\n";
    }
    outFile << "memory: SomeValue KB\n\n";

    // Suffix Array
    SuffixArray suffixArray(text);
    outFile << "Suffix Array:\n";
    for (const auto& pattern : patternList) {
        auto [result, timeTaken] = measureTime([&]() {
            return suffixArray.countOccurrences(pattern);
        });
        outFile << "time (1): " << (result > 0 ? "yes" : "no") << "\n";

        auto [count, timeTaken2] = measureTime([&]() {
            return suffixArray.countOccurrences(pattern);
        });
        outFile << "time (2): " << count << "\n";

        auto [positions, timeTaken3] = measureTime([&]() {
            return suffixArray.findOccurrences(pattern);
        });
        outFile << "time (3): ";
        for (int pos : positions) {
            outFile << pos << " ";
        }
        outFile << "\n";

        outFile << "\n";
    }
    outFile << "memory: SomeValue KB\n";

    outFile.close();

    return 0;
}
