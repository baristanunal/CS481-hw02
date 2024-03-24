#include "suffix_array.h"
#include <iostream>
#include <chrono>
#include <string>

// Function to generate pattern of given length with all 'G's except the last character which is 'C'
std::string generatePattern(int length) {
    std::string pattern(length - 1, 'G');
    pattern += 'C'; // Last character is 'C'
    return pattern;
}

// Function to test time taken for each function with different pattern lengths
void testSuffixArray(const std::string& text) {
    std::cout << "Text length: " << text.length() << "\n" << std::endl;

    // Generate patterns of lengths 5000, 10000, ..., 50000
    for (int patternLength = 2000; patternLength <= 20000; patternLength += 2000) {
        std::string pattern = generatePattern(patternLength);
        SuffixArray sa(text);

        // Test Contains Pattern
        auto start = std::chrono::high_resolution_clock::now();
        bool contains = sa.containsPattern(pattern);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> elapsed = end - start;
        std::cout << "Pattern length: " << patternLength << ", Contains Pattern: " << elapsed.count() << " ms" << std::endl;

        // Test Count Occurrences
        start = std::chrono::high_resolution_clock::now();
        int occurrences = sa.countOccurrences(pattern);
        end = std::chrono::high_resolution_clock::now();
        elapsed = end - start;
        std::cout << "Pattern length: " << patternLength << ", Count Occurrences: " << elapsed.count() << " ms" << std::endl;

        // Test Find Occurrences
        start = std::chrono::high_resolution_clock::now();
        std::vector<int> positions = sa.findOccurrences(pattern);
        end = std::chrono::high_resolution_clock::now();
        elapsed = end - start;
        std::cout << "Pattern length: " << patternLength << ", Find Occurrences: " << elapsed.count() << " ms\n" << std::endl;
    }
}

int main() {
    // Generate fixed text with 99999 'G's followed by a 'C'
    std::string text(99999, 'G');
    text += 'C';

    // Test SuffixArray with different pattern lengths
    testSuffixArray(text);

    return 0;
}
