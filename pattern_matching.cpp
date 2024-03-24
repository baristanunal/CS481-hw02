/*
# CS481 Homework 2
# Author:   Barış Tan Ünal
# Date:     19/03/2024
# Desc:     This program takes a pattern and a text as input and returns whether p is in t, occurred how many times, the indices of the text where the pattern is found, and the memory usage.
*/

#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <cstring>
#include <iomanip>
#include <sys/resource.h>
#include "suffix_tree.h"
#include "suffix_array.h"

/*
    generatePattern Function
    Input: int length
    Output: std::string pattern
    Desc: This function generates a pattern of given length with all 'G's except the last character which is 'C'
*/
std::string generatePattern(int length) {
    std::string pattern(length - 1, 'G');
    pattern += 'C'; // Last character is 'C'
    return pattern;
}

/*
    getPeakMemoryUsage Function
    Input: void
    Output: long
    Desc: This function returns the peak memory usage of the program
*/
long getPeakMemoryUsage() {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return usage.ru_maxrss; // in KB
}

/*
    testSuffixTree Function
    Input: const std::string& text
    Output: void
    Desc: This function tests the time taken for each function with different pattern lengths
*/
void testSuffixTree(const std::string& text) {
    std::cout << "Suffix Tree:" << std::endl;

    std::vector<double> times1, times2, times3;
    SuffixTree st(text);

    // Generate patterns of lengths 400, 4000, ..., 40000
    for (int patternLength = 400; patternLength <= 4000; patternLength += 400) {
        std::string pattern = generatePattern(patternLength);

        // Test isPatternInText
        auto start = std::chrono::high_resolution_clock::now();
        bool contains = st.isPatternInText(pattern);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> elapsed = end - start;
        times1.push_back(elapsed.count());

        // Test Count Occurrences
        start = std::chrono::high_resolution_clock::now();
        int occurrences = st.countOccurrences(pattern);
        end = std::chrono::high_resolution_clock::now();
        elapsed = end - start;
        times2.push_back(elapsed.count());

        // Test Find Occurrences
        start = std::chrono::high_resolution_clock::now();
        std::vector<int> positions = st.findOccurrences(pattern);
        end = std::chrono::high_resolution_clock::now();
        elapsed = end - start;
        times3.push_back(elapsed.count());
    }

    // Calculate peak memory usage
     int memoryUsage = getPeakMemoryUsage();

    // Output the results
    std::cout << "time (1): ";
    for (const auto& time : times1) {
        std::cout << std::fixed << std::setprecision(4) << time << "ms, ";
    }
    std::cout << "--> O(n)";
    std::cout << std::endl;

    std::cout << "time (2): ";
    for (const auto& time : times2) {
        std::cout << std::fixed << std::setprecision(4) << time << "ms, ";
    }
    std::cout << "--> O(n+k)";
    std::cout << std::endl;

    std::cout << "time (3): ";
    for (const auto& time : times3) {
        std::cout << std::fixed << std::setprecision(4) << time << "ms, ";
    }
    std::cout << "--> O(n+k)";
    std::cout << std::endl;

    std::cout << "memory: " << memoryUsage << " KB" << std::endl;
}

/*
    testSuffixArray Function
    Input: const std::string& text
    Output: void
    Desc: This function tests the time taken for each function with different pattern lengths
*/
void testSuffixArray(const std::string& text) {
    std::cout << "\nSuffix Array:" << std::endl;

    std::vector<double> times1, times2, times3;
    SuffixArray sa(text);

    // Generate patterns of lengths 2000, 2000, ..., 20000
    for (int patternLength = 2000; patternLength <= 20000; patternLength += 2000) {
        std::string pattern = generatePattern(patternLength);

        // Test Contains Pattern
        auto start = std::chrono::high_resolution_clock::now();
        bool contains = sa.containsPattern(pattern);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> elapsed = end - start;
        times1.push_back(elapsed.count());

        // Test Count Occurrences
        start = std::chrono::high_resolution_clock::now();
        int occurrences = sa.countOccurrences(pattern);
        end = std::chrono::high_resolution_clock::now();
        elapsed = end - start;
        times2.push_back(elapsed.count());

        // Test Find Occurrences
        start = std::chrono::high_resolution_clock::now();
        std::vector<int> positions = sa.findOccurrences(pattern);
        end = std::chrono::high_resolution_clock::now();
        elapsed = end - start;
        times3.push_back(elapsed.count());
    }

    // Calculate peak memory usage
    int memoryUsage = getPeakMemoryUsage();

    // Output the results
    std::cout << "time (1): ";
    for (const auto& time : times1) {
        std::cout << std::fixed << std::setprecision(4) << time << "ms, ";
    }
    std::cout << "--> O(nlogm)";
    std::cout << std::endl;

    std::cout << "time (2): ";
    for (const auto& time : times2) {
        std::cout << std::fixed << std::setprecision(4) << time << "ms, ";
    }
    std::cout << "--> O(nlogm)";
    std::cout << std::endl;

    std::cout << "time (3): ";
    for (const auto& time : times3) {
        std::cout << std::fixed << std::setprecision(4) << time << "ms, ";
    }
    std::cout << "--> O(nlogm+k)";
    std::cout << std::endl;

    std::cout << "memory: " << memoryUsage << " KB" << std::endl;
}

/*
    readFasta Function
    Input: const std::string& filename
    Output: std::string
    Desc: This function reads a FASTA file and returns the sequence
*/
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

    // Generate fixed texts with 9999 'G's followed by a 'C' and 99999 'G's followed by a 'C'
    std::string fixedTextST(19999, 'G');
    fixedTextST += 'C';

    std::string fixedTextSA(99999, 'G');
    fixedTextSA += 'C';

    // Test SuffixTree with different pattern lengths
    testSuffixTree(fixedTextST);

    // Test SuffixArray with different pattern lengths
    testSuffixArray(fixedTextSA);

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
    outFile << "\nSuffix Array:\n";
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
