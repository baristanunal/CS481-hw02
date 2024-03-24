/*
# CS481 Homework 2
# Author:  Barış Tan Ünal
# Date:   19/03/2024
# Desc:   This class is a suffix tree implementation to find patterns in a text.
*/

#include "suffix_tree.h"

SuffixTreeNode::SuffixTreeNode() {}

SuffixTreeNode::~SuffixTreeNode() {
    for (auto& kv : children) {
        delete kv.second;
    }
}

SuffixTree::SuffixTree(const std::string& text) {
    root = new SuffixTreeNode();
    for (int i = 0; i < text.length(); ++i) {
        insertSuffix(text, i);
    }
}

SuffixTree::~SuffixTree() {
    delete root;
}

void SuffixTree::insertSuffix(const std::string& text, int startPos) {
    SuffixTreeNode* current = root;
    for (int i = startPos; i < text.length(); ++i) {
        char ch = text[i];
        if (current->children.find(ch) == current->children.end()) {
            current->children[ch] = new SuffixTreeNode();
        }
        current = current->children[ch];
        current->positions.push_back(startPos);
    }
}

bool SuffixTree::isPatternInText(const std::string& pattern) {
    SuffixTreeNode* current = root;
    for (char ch : pattern) {
        if (current->children.find(ch) == current->children.end()) {
            return false;
        }
        current = current->children[ch];
    }
    return true;
}

int SuffixTree::countOccurrences(const std::string& pattern) {
    SuffixTreeNode* current = root;
    for (char ch : pattern) {
        if (current->children.find(ch) == current->children.end()) {
            return 0;
        }
        current = current->children[ch];
    }
    return current->positions.size();
}

std::vector<int> SuffixTree::findOccurrences(const std::string& pattern) {
    SuffixTreeNode* current = root;
    for (char ch : pattern) {
        if (current->children.find(ch) == current->children.end()) {
            return std::vector<int>();
        }
        current = current->children[ch];
    }
    return current->positions;
}
