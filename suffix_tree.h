/*
# CS481 Homework 2
# Author:  Barış Tan Ünal
# Date:   19/03/2024
# Desc:   This class is a suffix tree implementation to find patterns in a text.
*/

#ifndef SUFFIX_TREE_H
#define SUFFIX_TREE_H

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

class SuffixTreeNode {
public:
    std::unordered_map<char, SuffixTreeNode*> children;
    std::vector<int> positions;

    SuffixTreeNode();
    ~SuffixTreeNode();
};

class SuffixTree {
private:
    SuffixTreeNode* root;

    void insertSuffix(const std::string& text, int startPos);

public:
    SuffixTree(const std::string& text);
    ~SuffixTree();

    bool isPatternInText(const std::string& pattern);
    int countOccurrences(const std::string& pattern);
    std::vector<int> findOccurrences(const std::string& pattern);
};

#endif /* SUFFIX_TREE_H */
