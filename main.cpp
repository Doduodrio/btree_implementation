// CS 008 Honors Project: B-Tree Implementation
// Isaac Cheng, 10709963
// Submission Date: 12/07/2025

#include <iostream>
#include "tree.h"

int main() {
    tree* btree = new tree(5);

    int num_elements;
    std::cout<<"Enter the number of elements : ";
    std::cin>>num_elements;

    int input;
    for (int i=1; i<=num_elements; i++) {
        std::cout<<"Enter the element "<<i<<" : ";
        std::cin>>input;
        btree->insert_key(input);
    }

    std::cout<<"\nConstructed B-Tree :"<<std::endl;
    btree->print();

    std::cout<<"\nEnter key to delete: ";
    std::cin>>input;
    while (input!=0) {
        btree->delete_key(input);
        std::cout<<"B-Tree after deleting "<<input<<std::endl;
        btree->print();
        std::cout<<"\nEnter key to delete: ";
        std::cin>>input;
    }

    return 0;
}