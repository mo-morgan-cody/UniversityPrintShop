#pragma once

#include <iostream>
#include <string>
using namespace std;

// Paper Record
struct PaperRecord {
    int id;
    string name;
    int quantity;
};

// BST Node
class PaperNode {
public:
    PaperRecord data;
    PaperNode* left;
    PaperNode* right;

    PaperNode(PaperRecord value);
};

// Paper Stock Binary Search Tree
class PaperStock {
private:
    PaperNode* root;

    void insert(PaperRecord value);
    PaperNode* search(PaperNode* current, int id);
    void inorder(PaperNode* current);
    void clear(PaperNode* current);

public:
    PaperStock();
    ~PaperStock();

    // Prevent copying to avoid memory problems
    PaperStock(const PaperStock&) = delete;
    PaperStock& operator=(const PaperStock&) = delete;

    bool receivePaper(int id, string name, int quantity);
    void checkStock(int id);
    bool issuePaper(int id, int quantity);
    void listStock();
};