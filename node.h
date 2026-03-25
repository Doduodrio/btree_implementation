#ifndef NODE_H
#define NODE_H

#include <iostream>

class node {
    private:
        size_t keys_used;
        size_t max_keys;
        int* keys;
        node** pointers;
        bool leaf;
    
    public:
        // constructor and destructor
        node();
        node(size_t max_keys, bool leaf);
        node(size_t keys_used, size_t max_keys, std::initializer_list<int> keys, std::initializer_list<node*> pointers, bool leaf);
        ~node();

        // getters
        size_t get_keys_used() const;
        size_t get_max_keys() const;
        int* get_keys() const;
        node** get_pointers() const;
        bool is_leaf() const;

        // setters
        void increment_keys_used();
        void decrement_keys_used();
        void set_keys_used(int keys_used);
        void set_leaf(bool leaf);

        // operator overloads
        friend std::ostream& operator<<(std::ostream& os, const node& object);
};

#endif