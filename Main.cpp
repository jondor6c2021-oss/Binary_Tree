#include "BinarySearchTree.h"
#include <cassert>
#include <iostream>

int main() {
    TTreeNode* root = nullptr;

  
    for (int v : {10, 5, 15, 3, 7, 12, 18}) InsertSorted(root, v);

    assert(Contains(root, 7));
    assert(!Contains(root, 4));

    std::cout << "InOrder: ";
    PrintInOrder(root);               
    std::cout << "\nHeight: " << Height(root) << '\n';  

    int arr[10] = { 0 };
    ExtractToArray(root, arr, 10);
    for (int i = 0; i < 7; ++i) std::cout << arr[i] << ' '; 
    std::cout << "\n";

    Delete(root, 5);                    
    std::cout << "After delete(5): ";
    PrintInOrder(root);

    Flush(root);
    assert(!root);
}
