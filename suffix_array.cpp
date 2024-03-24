/*
# CS481 Homework 2
# Author:  Barış Tan Ünal
# Date:   19/03/2024
# Desc:   This class is a suffix array implementation to find patterns in a text.
*/

#include "suffix_array.h"

// Functor to compare suffixes
struct CompareSuffix {
    const std::string& text;
    CompareSuffix(const std::string& t) : text(t) {}
    bool operator()(int i, int j) const {
        return text.substr(i) < text.substr(j);
    }
};

SuffixArray::SuffixArray(const std::string& txt) : text(txt) {
    constructSuffixArray();
}

void SuffixArray::constructSuffixArray() {
    int n = text.length();
    suffixArr.resize(n);
    
    // Initialize suffix array
    for (int i = 0; i < n; ++i)
        suffixArr[i] = i;

    // Sort the suffixes using the comparator functor
    CompareSuffix cmp(text);
    std::sort(suffixArr.begin(), suffixArr.end(), cmp);
}

bool SuffixArray::containsPattern(const std::string& pattern) const {
    int m = pattern.length();
    int n = text.length();
    int left = 0, right = n - 1;

    // Binary search for the pattern
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int res = text.compare(suffixArr[mid], m, pattern);
        if (res == 0)
            return true;
        else if (res < 0)
            left = mid + 1;
        else
            right = mid - 1;
    }
    return false;
}

int SuffixArray::countOccurrences(const std::string& pattern) const {
    int m = pattern.length();
    int n = text.length();
    int count = 0;

    // Binary search for the pattern
    for (int i = 0; i < n; ++i) {
        if (text.compare(suffixArr[i], m, pattern) == 0)
            count++;
    }
    return count;
}

std::vector<int> SuffixArray::findOccurrences(const std::string& pattern) const {
    std::vector<int> positions;
    int m = pattern.length();
    int n = text.length();

    // Binary search for the pattern
    for (int i = 0; i < n; ++i) {
        if (text.compare(suffixArr[i], m, pattern) == 0)
            positions.push_back(suffixArr[i]);
    }
    return positions;
}
