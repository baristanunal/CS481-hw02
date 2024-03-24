/*
# CS481 Homework 2
# Author:  Barış Tan Ünal
# Date:   19/03/2024
# Desc:   This program takes a pattern and a text as input and returns whether p is in t, occurred how many times, the indices of the text where the pattern is found, and the memory usage.
*/

#include <iostream>
#include <string>
#include <unordered_map>

class SuffixTreeNode {
public:
    std::unordered_map<char, SuffixTreeNode*> children;
    int start;
    int* end;
    SuffixTreeNode(int start, int* end);
};

SuffixTreeNode::SuffixTreeNode(int start, int* end) {
    this->start = start;
    this->end = end;
}

class SuffixTree {
private:
    SuffixTreeNode* root;
    std::string text;

    // Function to create a new suffix tree node
    SuffixTreeNode* createNode(int start, int* end) {
        return new SuffixTreeNode(start, end);
    }

    // Function to extend suffix tree with a new suffix
    void extendSuffixTree(int pos) {
        // Implementation of Ukkonen's algorithm to extend suffix tree
    }

public:
    // Constructor to build suffix tree from a text
    SuffixTree(const std::string& text) {
        this->text = text;
        this->root = createNode(-1, new int(-1));
        for (int i = 0; i < text.length(); ++i) {
            extendSuffixTree(i);
        }
    }

    // Function to check if a pattern is in the text
    bool containsPattern(const std::string& pattern) {
        // Implementation of pattern matching in suffix tree
        // Return true if pattern is found, false otherwise
    }
};

bool SuffixTree::containsPattern(const std::string& pattern) {
    SuffixTreeNode* curr = root;
    int i = 0;
    while (i < pattern.length()) {
        char c = pattern[i];
        if (curr->children.find(c) == curr->children.end()) {
            return false; // Pattern not found
        }
        SuffixTreeNode* next = curr->children[c];
        int j = next->start;
        while (j <= *(next->end) && i < pattern.length()) {
            if (text[j] != pattern[i]) {
                return false; // Pattern not found
            }
            ++j;
            ++i;
        }
        if (j > *(next->end)) {
            curr = next;
        } else {
            return false; // Pattern not found
        }
    }
    return true; // Pattern found
}

