#ifndef TREE_H
#define TREE_H

#include "node.h"

class tree {
    private:
        node* root;
        size_t m;

        // private helper functions
        void copy_tree(node* root);
        void destructor(node* root);
        void insert_not_full(node* root, int key);
        void split_child_and_insert(node* root, int i, node* child, int key);
        void delete_key_from_node(node* root, int key);
        void merge_children(node* root, int i);
        void print(node* root);
    
    public:
        tree();
        tree(int m);
        tree(int m, std::initializer_list<int> keys);
        tree(const tree& other);
        ~tree();

        node* get_root() const;
        size_t get_m() const;
        void insert_key(int key);
        void delete_key(int key);
        bool contains_key(int key);
        void print();
        void print_inorder(node* root);
};

#endif