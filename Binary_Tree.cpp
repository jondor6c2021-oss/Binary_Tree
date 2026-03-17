#include "BinarySearchTree.h"
#include <iostream>
#include <stdexcept>


static void _InsertRec(TTreeNode*& pRoot, int const Data) {
    if (!pRoot) {                     
        pRoot = MakeNode(Data);
        return;
    }
    if (Data < pRoot->Data)           
        _InsertRec(pRoot->pLeft, Data);
    else if (Data > pRoot->Data)       
        _InsertRec(pRoot->pRight, Data);
    
}


TTreeNode* MakeNode(int const Data) {
    return new TTreeNode(Data);   
}

void InsertSorted(TTreeNode*& pRoot, int const Data) {
    _InsertRec(pRoot, Data);
}

static bool _ContainsRec(const TTreeNode* pRoot, int const Data) {
    if (!pRoot) return false;
    if (Data == pRoot->Data)          return true;
    if (Data < pRoot->Data)          return _ContainsRec(pRoot->pLeft, Data);
    else                              return _ContainsRec(pRoot->pRight, Data);
}

bool Contains(const TTreeNode* const pRoot, int const Data) {
    return _ContainsRec(pRoot, Data);
}


static void _DeleteRec(TTreeNode*& pRoot, int const Data) {
    if (!pRoot) return;                         

    if (Data < pRoot->Data) {
        _DeleteRec(pRoot->pLeft, Data);
    }
    else if (Data > pRoot->Data) {
        _DeleteRec(pRoot->pRight, Data);
    }
    else {                                    
        if (!pRoot->pLeft && !pRoot->pRight) {  
            delete pRoot;
            pRoot = nullptr;
        }
        else if (!pRoot->pLeft) {              
            TTreeNode* tmp = pRoot;
            pRoot = pRoot->pRight;
            delete tmp;
        }
        else if (!pRoot->pRight) {             
            TTreeNode* tmp = pRoot;
            pRoot = pRoot->pLeft;
            delete tmp;
        }
        else {                                 
            TTreeNode** succ = &pRoot->pRight;
            while ((*succ)->pLeft) succ = &(*succ)->pLeft;
            pRoot->Data = (*succ)->Data;         
            _DeleteRec(pRoot->pRight, (*succ)->Data);  
        }
    }
}

void Delete(TTreeNode*& pRoot, int const Data) {
    _DeleteRec(pRoot, Data);
}


static void _FlushRec(TTreeNode* pRoot) {
    if (!pRoot) return;
    _FlushRec(pRoot->pLeft);
    _FlushRec(pRoot->pRight);
    delete pRoot;
}

void Flush(TTreeNode*& pRoot) {
    _FlushRec(pRoot);
    pRoot = nullptr;
}


static int _HeightRec(const TTreeNode* pRoot) {
    if (!pRoot) return -1;          
    int left = _HeightRec(pRoot->pLeft);
    int right = _HeightRec(pRoot->pRight);
    return std::max(left, right) + 1;
}

int Height(const TTreeNode* const pRoot) {
    return _HeightRec(pRoot);
}


static int _CountRec(const TTreeNode* pRoot) {
    if (!pRoot) return 0;
    return 1 + _CountRec(pRoot->pLeft) + _CountRec(pRoot->pRight);
}

int CountNodes(const TTreeNode* const pRoot) {
    return _CountRec(pRoot);
}

static void _ExtractInOrder(const TTreeNode* pRoot, int* pArray,
    size_t& idx, size_t const Size) {
    if (!pRoot || idx >= Size) return;
    _ExtractInOrder(pRoot->pLeft, pArray, idx, Size);
    if (idx < Size) pArray[idx++] = pRoot->Data;
    _ExtractInOrder(pRoot->pRight, pArray, idx, Size);
}

void ExtractToArray(const TTreeNode* const pRoot,
    int* const pArray,
    size_t const Size) {
    size_t idx = 0;
    _ExtractInOrder(pRoot, pArray, idx, Size);
}

static void _PrintInOrder(const TTreeNode* pRoot) {
    if (!pRoot) return;
    _PrintInOrder(pRoot->pLeft);
    std::cout << pRoot->Data << ' ';
    _PrintInOrder(pRoot->pRight);
}

void PrintInOrder(const TTreeNode* const pRoot) { _PrintInOrder(pRoot); }

static void _PrintPostOrder(const TTreeNode* pRoot) {
    if (!pRoot) return;
    _PrintPostOrder(pRoot->pLeft);
    _PrintPostOrder(pRoot->pRight);
    std::cout << pRoot->Data << ' ';
}

void PrintPostOrder(const TTreeNode* const pRoot) { _PrintPostOrder(pRoot); }

static void _PrintPreOrder(const TTreeNode* pRoot) {
    if (!pRoot) return;
    std::cout << pRoot->Data << ' ';
    _PrintPreOrder(pRoot->pLeft);
    _PrintPreOrder(pRoot->pRight);
}

void PrintPreOrder(const TTreeNode* const pRoot) { _PrintPreOrder(pRoot); }

static void _PrintTree(const TTreeNode* pRoot, size_t const Indent = 0) {
    if (!pRoot) return;
    for (size_t i = 0; i < Indent; ++i) std::cout << "  ";
    std::cout << pRoot->Data << '\n';
    _PrintTree(pRoot->pLeft, Indent + 1);
    _PrintTree(pRoot->pRight, Indent + 1);
}

void PrintTree(const TTreeNode* const pRoot, size_t const Indent) {
    _PrintTree(pRoot, Indent);
}
