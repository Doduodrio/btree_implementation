#include "node.h"

// default constructor
node::node() : keys_used(0), max_keys(0), pointers(nullptr), keys(nullptr), leaf(true) {}

// constructor with size only
node::node(size_t max_keys, bool leaf) : keys_used(0), max_keys(max_keys), pointers(new node*[max_keys+1]{0}), keys(new int[max_keys]{0}), leaf(leaf) {}

// constructor with initializer list
node::node(size_t keys_used, size_t max_keys, std::initializer_list<int> keys, std::initializer_list<node*> pointers, bool leaf)
    : keys_used(keys_used), max_keys(max_keys), pointers(new node*[max_keys+1]{0}), keys(new int[max_keys]{0}), leaf(leaf) {
    int i = 0;
    for (auto key: keys) {this->keys[i++] = key;}
    i = 0;
    for (auto pointer: pointers) {this->pointers[i++] = pointer;}
}

// destructor
node::~node() {
    if (pointers) {delete [] pointers;}
    if (keys) {delete[] keys;}
}

// getters
size_t node::get_keys_used() const {return keys_used;}
size_t node::get_max_keys() const {return max_keys;}
int* node::get_keys() const {return keys;}
node** node::get_pointers() const {return pointers;}
bool node::is_leaf() const {return leaf;}

// setters
void node::increment_keys_used() {this->keys_used++;}
void node::decrement_keys_used() {this->keys_used--;}
void node::set_keys_used(int keys_used) {this->keys_used = keys_used;}
void node::set_leaf(bool leaf) {this->leaf = leaf;}

std::ostream& operator<<(std::ostream& os, const node& object) {
    os<<"[ ";
    for (int i=0; i<object.max_keys; i++) {
        if (i<object.keys_used) {os<<object.keys[i]<<" ";}
        else {os<<"_ ";}
    }
    std::cout<<"]";
    return os;
}