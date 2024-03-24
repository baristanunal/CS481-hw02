/*
# CS481 Homework 2
# Author:  Barış Tan Ünal
# Date:   19/03/2024
# Desc:   This class is a suffix tree implementation to find patterns in a text.
*/

#include "suffix_tree.h"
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
void testSuffixTree(const std::string& text) {
    std::cout << "Text length: " << text.length() << "\n" << std::endl;
    SuffixTree st(text);

    // Generate patterns of lengths 5000, 10000, ..., 50000
    for (int patternLength = 200; patternLength <= 2000; patternLength += 200) {
        std::string pattern = generatePattern(patternLength);

        // Test isPatternInText
        auto start = std::chrono::high_resolution_clock::now();
        bool contains = st.isPatternInText(pattern);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> elapsed = end - start;
        std::cout << "Pattern length: " << patternLength << ", isPatternInText: " << elapsed.count() << " ms" << std::endl;

        // Test countOccurrences
        start = std::chrono::high_resolution_clock::now();
        int occurrences = st.countOccurrences(pattern);
        end = std::chrono::high_resolution_clock::now();
        elapsed = end - start;
        std::cout << "Pattern length: " << patternLength << ", countOccurrences: " << elapsed.count() << " ms" << std::endl;

        // Test findOccurrences
        start = std::chrono::high_resolution_clock::now();
        std::vector<int> positions = st.findOccurrences(pattern);
        end = std::chrono::high_resolution_clock::now();
        elapsed = end - start;
        std::cout << "Pattern length: " << patternLength << ", findOccurrences: " << elapsed.count() << " ms\n" << std::endl;
    }
}

int main() {
    // Generate fixed text with 99999 'G's followed by a 'C'
    std::string text(9999, 'G');
    text += 'C';

    // Test SuffixTree with different pattern lengths
    testSuffixTree(text);

    return 0;
}
