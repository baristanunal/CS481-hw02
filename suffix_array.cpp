/*
# CS481 Homework 2
# Author:  Barış Tan Ünal
# Date:   19/03/2024
# Desc:   This class is a suffix array implementation to find patterns in a text.
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

class SuffixArray {
private:
    std::string text;
    std::vector<int> suffixArr;

    // Comparator function for sorting suffixes
    static bool compareSuffix(const std::string& text, const int& i, const int& j) {
        return text.substr(i) < text.substr(j);
    }

    // Function to construct the suffix array
    void constructSuffixArray() {
        int n = text.length();
        suffixArr.resize(n);
        
        // Initialize suffix array
        for (int i = 0; i < n; ++i)
            suffixArr[i] = i;

        // Sort the suffixes using the comparator function
        std::sort(suffixArr.begin(), suffixArr.end(), [this](int i, int j) { return compareSuffix(this->text, i, j); });
    }

public:
    // Constructor
    SuffixArray(const std::string& txt) : text(txt) {
        constructSuffixArray();
    }

    // Function to check if pattern P is in text T
    bool containsPattern(const std::string& pattern) const {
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

    // Function to count occurrences of pattern P in text T
    int countOccurrences(const std::string& pattern) const {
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

    // Function to find positions of occurrences of pattern P in text T
    std::vector<int> findOccurrences(const std::string& pattern) const {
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
};

int main() {
    std::string text = "banana";
    SuffixArray sa(text);

    std::string pattern = "an";
    std::cout << "Is \"" << pattern << "\" in \"" << text << "\"? " << std::boolalpha << sa.containsPattern(pattern) << std::endl;
    std::cout << "Occurrences of \"" << pattern << "\" in \"" << text << "\": " << sa.countOccurrences(pattern) << std::endl;
    std::vector<int> occurrences = sa.findOccurrences(pattern);
    std::cout << "Positions of \"" << pattern << "\" in \"" << text << "\": ";
    for (int pos : occurrences) {
        std::cout << pos << " ";
    }
    std::cout << std::endl;

    return 0;
}
