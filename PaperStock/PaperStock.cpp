#include "PaperStock.h"

// PaperNode Constructor
PaperNode::PaperNode(PaperRecord value) {
    data = value;
    left = nullptr;
    right = nullptr;
}

// PaperStock Constructor
PaperStock::PaperStock() {
    root = nullptr;
}

// Insert a new paper record into the BST
void PaperStock::insert(PaperRecord value) {
    PaperNode* newNode = new PaperNode(value);

    if (root == nullptr) {
        root = newNode;
        return;
    }

    PaperNode* current = root;
    PaperNode* parent = nullptr;

    while (current != nullptr) {
        parent = current;

        if (value.id < current->data.id) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    if (value.id < parent->data.id) {
        parent->left = newNode;
    }
    else {
        parent->right = newNode;
    }
}

// Search for a paper using its ID
PaperNode* PaperStock::search(PaperNode* current, int id) {
    if (current == nullptr || current->data.id == id) {
        return current;
    }

    if (id < current->data.id) {
        return search(current->left, id);
    }

    return search(current->right, id);
}

// Receive new paper or increase existing quantity
bool PaperStock::receivePaper(int id, string name, int quantity) {
    if (id <= 0 || name.empty() || quantity <= 0) {
        cout << "Invalid paper information." << endl;
        return false;
    }

    PaperNode* found = search(root, id);

    if (found != nullptr) {
        found->data.quantity += quantity;

        cout << "Paper quantity updated successfully." << endl;
        cout << "New quantity: " << found->data.quantity << endl;

        return true;
    }

    PaperRecord newPaper;
    newPaper.id = id;
    newPaper.name = name;
    newPaper.quantity = quantity;

    insert(newPaper);

    cout << "New paper added successfully." << endl;

    return true;
}

// Check the quantity of a specific paper
void PaperStock::checkStock(int id) {
    PaperNode* found = search(root, id);

    if (found == nullptr) {
        cout << "Paper not found." << endl;
        return;
    }

    cout << "\nPaper ID: " << found->data.id << endl;
    cout << "Paper Name: " << found->data.name << endl;
    cout << "Available Quantity: " << found->data.quantity << endl;
}

// Issue paper from stock
bool PaperStock::issuePaper(int id, int quantity) {
    if (quantity <= 0) {
        cout << "Invalid quantity." << endl;
        return false;
    }

    PaperNode* found = search(root, id);

    if (found == nullptr) {
        cout << "Paper not found." << endl;
        return false;
    }

    if (found->data.quantity < quantity) {
        cout << "Not enough paper in stock." << endl;
        cout << "Available quantity: "
             << found->data.quantity << endl;
        return false;
    }

    found->data.quantity -= quantity;

    cout << "Paper issued successfully." << endl;
    cout << "Remaining quantity: "
         << found->data.quantity << endl;

    return true;
}

// Display all papers in sorted order by ID
void PaperStock::inorder(PaperNode* current) {
    if (current == nullptr) {
        return;
    }

    inorder(current->left);

    cout << "ID: " << current->data.id
         << " | Name: " << current->data.name
         << " | Quantity: " << current->data.quantity
         << endl;

    inorder(current->right);
}

// Display the complete stock
void PaperStock::listStock() {
    if (root == nullptr) {
        cout << "Paper stock is empty." << endl;
        return;
    }

    cout << "\n========== PAPER STOCK ==========\n";
    inorder(root);
    cout << "=================================\n";
}

// Delete all nodes from the BST
void PaperStock::clear(PaperNode* current) {
    if (current == nullptr) {
        return;
    }

    clear(current->left);
    clear(current->right);

    delete current;
}

// Destructor
PaperStock::~PaperStock() {
    clear(root);
    root = nullptr;
}