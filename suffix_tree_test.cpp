#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include "suffix_tree.h"

using namespace std;

string generateRandomString(int length) {
    string str;
    static const char nucleotides[] = "ACGT";

    for (int i = 0; i < length; ++i) {
        str += nucleotides[rand() % (sizeof(nucleotides) - 1)];
    }

    return str;
}

void testConstruction(int textLength) {
    string text = generateRandomString(textLength);
    clock_t start = clock();
    SuffixTree suffixTree(text);
    clock_t end = clock();
    cout << "Time taken to construct suffix tree with text length " << textLength << ": " << double(end - start) / CLOCKS_PER_SEC << " seconds" << endl;
}

void testIsPatternInText(SuffixTree& suffixTree, const string& pattern) {
    clock_t start = clock();
    bool found = suffixTree.isPatternInText(pattern);
    clock_t end = clock();
    cout << "Time taken to check pattern in text with pattern length " << pattern.length() << ": " << double(end - start) / CLOCKS_PER_SEC << " seconds" << endl;
}

void testCountOccurrences(SuffixTree& suffixTree, const string& pattern) {
    clock_t start = clock();
    int count = suffixTree.countOccurrences(pattern);
    clock_t end = clock();
    cout << "Time taken to count occurrences with pattern length " << pattern.length() << ": " << double(end - start) / CLOCKS_PER_SEC << " seconds" << endl;
}

void testFindOccurrences(SuffixTree& suffixTree, const string& pattern) {
    clock_t start = clock();
    vector<int> occurrences = suffixTree.findOccurrences(pattern);
    clock_t end = clock();
    cout << "Time taken to find occurrences with pattern length " << pattern.length() << ": " << double(end - start) / CLOCKS_PER_SEC << " seconds" << endl;
}

int main() {
    srand(time(0));

    // Test construction time for different text lengths
    testConstruction(100);
    testConstruction(1000);
    testConstruction(10000);

    // Generate suffix tree once
    string text = generateRandomString(10000);
    SuffixTree suffixTree(text);

    // Test remaining functions with patterns of different lengths
    string pattern10 = generateRandomString(10);
    string pattern100 = generateRandomString(100);
    string pattern1000 = generateRandomString(1000);

    testIsPatternInText(suffixTree, pattern10);
    testIsPatternInText(suffixTree, pattern100);
    testIsPatternInText(suffixTree, pattern1000);

    testCountOccurrences(suffixTree, pattern10);
    testCountOccurrences(suffixTree, pattern100);
    testCountOccurrences(suffixTree, pattern1000);

    testFindOccurrences(suffixTree, pattern10);
    testFindOccurrences(suffixTree, pattern100);
    testFindOccurrences(suffixTree, pattern1000);

    return 0;
}
