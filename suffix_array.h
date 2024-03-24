/*
# CS481 Homework 2
# Author:  Barış Tan Ünal
# Date:   19/03/2024
# Desc:   This class is a suffix tree implementation to find patterns in a text.
*/

#ifndef SUFFIXARRAY_H
#define SUFFIXARRAY_H

#include <string>
#include <vector>
#include <algorithm>

class SuffixArray {
private:
    std::string text;
    std::vector<int> suffixArr;

    static bool compareSuffix(const std::string& text, const int& i, const int& j);
    void constructSuffixArray();

public:
    SuffixArray(const std::string& txt);
    bool containsPattern(const std::string& pattern) const;
    int countOccurrences(const std::string& pattern) const;
    std::vector<int> findOccurrences(const std::string& pattern) const;
};

#endif // SUFFIXARRAY_H
