#pragma once

#include <cstddef>   // size_t
#include <iostream>  // optional, nur für PrintX

// --- public interface --------------------------------------------------------

struct TTreeNode {
    int Data;
    TTreeNode* pLeft;
    TTreeNode* pRight;

    // Constructor for internal use only – the module exposes MakeNode()
    TTreeNode(int d) : Data(d), pLeft(nullptr), pRight(nullptr) {}
};

// Create a new node (exported)
TTreeNode* MakeNode(int const Data);

// Search
bool Contains(const TTreeNode* const pRoot, int const Data);

// Modification
void Delete(TTreeNode*& pRoot, int const Data);
void Flush(TTreeNode*& pRoot);

// Queries
int Height(const TTreeNode* const pRoot);
int CountNodes(const TTreeNode* const pRoot);
void ExtractToArray(const TTreeNode* const pRoot,
    int* const pArray,
    size_t const Size);

// Insertion
void InsertSorted(TTreeNode*& pRoot, int const Data);

// Debug / Test helpers (optional – can stay in the public section)
void PrintInOrder(const TTreeNode* const pRoot);
void PrintPostOrder(const TTreeNode* const pRoot);
void PrintPreOrder(const TTreeNode* const pRoot);
void PrintTree(const TTreeNode* const pRoot, size_t const Indent = 0);

