#include "suffix_array.h"
#include <iostream>
#include <chrono>
#include <random>
#include <ctime>

// Function to generate random text of given length using ACGT characters
std::string generateRandomText(int length) {
    std::string text;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 3);

    for (int i = 0; i < length; ++i) {
        int randNum = dis(gen);
        switch (randNum) {
            case 0:
                text += 'A';
                break;
            case 1:
                text += 'C';
                break;
            case 2:
                text += 'G';
                break;
            case 3:
                text += 'T';
                break;
        }
    }
    return text;
}

// Function to generate random pattern of given length using ACGT characters
std::string generateRandomPattern(int length) {
    return generateRandomText(length);
}

// Function to test time taken to build the suffix array
void testConstructSuffixArray(const std::string& text) {
    auto start = std::chrono::high_resolution_clock::now();
    SuffixArray sa(text);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Time taken to construct suffix array for text of length " << text.length() << ": " << elapsed.count() << " seconds" << std::endl;
}

// Function to test time taken for other functions using pre-built suffix array and pattern
void testSuffixArrayFunctions(const SuffixArray& sa, const std::string& pattern) {
    auto start = std::chrono::high_resolution_clock::now();
    bool contains = sa.containsPattern(pattern);
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Time taken to check if pattern is contained in text: " << elapsed.count() << " seconds" << std::endl;

    start = std::chrono::high_resolution_clock::now();
    int occurrences = sa.countOccurrences(pattern);
    end = std::chrono::high_resolution_clock::now();
    elapsed = end - start;
    std::cout << "Time taken to count occurrences of pattern in text: " << elapsed.count() << " seconds" << std::endl;

    start = std::chrono::high_resolution_clock::now();
    std::vector<int> positions = sa.findOccurrences(pattern);
    end = std::chrono::high_resolution_clock::now();
    elapsed = end - start;
    std::cout << "Time taken to find occurrences of pattern in text: " << elapsed.count() << " seconds" << std::endl;
}

int main() {
    // Generate random texts of lengths 100, 1000, and 10000
    std::string text100 = generateRandomText(100);
    std::string text1000 = generateRandomText(1000);
    std::string text10000 = generateRandomText(10000);

    // Test time taken to construct suffix array for each text
    std::cout << "Testing time taken to construct suffix array:" << std::endl;
    testConstructSuffixArray(text100);
    testConstructSuffixArray(text1000);
    testConstructSuffixArray(text10000);

    // Generate random patterns of lengths 10, 100, and 1000
    std::string pattern10 = generateRandomPattern(10);
    std::string pattern100 = generateRandomPattern(100);
    std::string pattern1000 = generateRandomPattern(1000);

    // Test suffix array functions for each text and pattern combination
    std::cout << "\nTesting time taken for other functions:" << std::endl;
    SuffixArray sa100(text100);
    std::cout << "\nFor text of length 100 and pattern of length 10:" << std::endl;
    testSuffixArrayFunctions(sa100, pattern10);
    std::cout << "\nFor text of length 100 and pattern of length 100:" << std::endl;
    testSuffixArrayFunctions(sa100, pattern100);
    std::cout << "\nFor text of length 100 and pattern of length 1000:" << std::endl;
    testSuffixArrayFunctions(sa100, pattern1000);

    SuffixArray sa1000(text1000);
    std::cout << "\nFor text of length 1000 and pattern of length 10:" << std::endl;
    testSuffixArrayFunctions(sa1000, pattern10);
    std::cout << "\nFor text of length 1000 and pattern of length 100:" << std::endl;
    testSuffixArrayFunctions(sa1000, pattern100);
    std::cout << "\nFor text of length 1000 and pattern of length 1000:" << std::endl;
    testSuffixArrayFunctions(sa1000, pattern1000);

    SuffixArray sa10000(text10000);
    std::cout << "\nFor text of length 10000 and pattern of length 10:" << std::endl;
    testSuffixArrayFunctions(sa10000, pattern10);
    std::cout << "\nFor text of length 10000 and pattern of length 100:" << std::endl;
    testSuffixArrayFunctions(sa10000, pattern100);
    std::cout << "\nFor text of length 10000 and pattern of length 1000:" << std::endl;
    testSuffixArrayFunctions(sa10000, pattern1000);

    return 0;
}
