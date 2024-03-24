#include <iostream>
#include <chrono>
#include <vector>
#include <cstring>
#include "suffix_tree.h"
#include "suffix_array.h"

// Function to generate fixed text
std::string generateFixedText() {
    return std::string(99999, 'G') + 'C';
}

// Function to generate fixed patterns
std::vector<std::string> generateFixedPatterns() {
    std::vector<std::string> patterns;
    for (int i = 1; i <= 10; ++i) {
        patterns.push_back(std::string(i * 2000 - 1, 'G') + 'C');
    }
    return patterns;
}

// Function to measure execution time
template<typename Func, typename... Args>
auto measureTime(Func func, Args&&... args) {
    auto start = std::chrono::high_resolution_clock::now();
    auto result = func(std::forward<Args>(args)...);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = end - start;
    return std::make_pair(result, elapsed.count());
}

int main(int argc, char* argv[]) {
    std::string text = generateFixedText();
    std::vector<std::string> patterns = generateFixedPatterns();

    // Suffix Tree
    SuffixTree suffixTree(text);
    std::cout << "Suffix Tree:\n";
    for (const auto& pattern : patterns) {
        auto [result1, timeTaken1] = measureTime([&]() {
            return suffixTree.isPatternInText(pattern);
        });
        std::cout << "time (1): " << timeTaken1 << "ms, ";

        auto [result2, timeTaken2] = measureTime([&]() {
            return suffixTree.countOccurrences(pattern);
        });
        std::cout << timeTaken2 << "ms, ";

        auto [positions, timeTaken3] = measureTime([&]() {
            return suffixTree.findOccurrences(pattern);
        });
        std::cout << timeTaken3 << "ms";
        if (&pattern != &patterns.back()) {
            std::cout << ", ";
        } else {
            std::cout << "\n";
        }
    }

    // Suffix Array
    SuffixArray suffixArray(text);
    std::cout << "\nSuffix Array:\n";
    for (const auto& pattern : patterns) {
        auto [result1, timeTaken1] = measureTime([&]() {
            return suffixArray.containsPattern(pattern);
        });
        std::cout << "time (1): " << timeTaken1 << "ms, ";

        auto [result2, timeTaken2] = measureTime([&]() {
            return suffixArray.countOccurrences(pattern);
        });
        std::cout << timeTaken2 << "ms, ";

        auto [positions, timeTaken3] = measureTime([&]() {
            return suffixArray.findOccurrences(pattern);
        });
        std::cout << timeTaken3 << "ms";
        if (&pattern != &patterns.back()) {
            std::cout << ", ";
        } else {
            std::cout << "\n";
        }
    }

    return 0;
}
