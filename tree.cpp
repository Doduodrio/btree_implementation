#include "tree.h"

// constructors
tree::tree() : root(nullptr), m(0) {}
tree::tree(int m) : root(nullptr), m(m) {}
tree::tree(int m, std::initializer_list<int> keys) : root(nullptr), m(m) {for (int x: keys) {insert_key(x);}}
tree::tree(const tree& other) : root(nullptr), m(other.m) {copy_tree(other.root);}

// destructor
tree::~tree() {if (root) {destructor(root);}}

// getters
node* tree::get_root() const {return root;}
size_t tree::get_m() const {return m;}

void tree::insert_key(int key) {
    // insert key in tree

    if (!root) {
        // tree is empty, so make new root
        root = new node(1, m-1, {key}, {}, true);
    }
    else if (root->get_keys_used()==root->get_max_keys()) {
        // root is full, so split root and insert key
        node* new_root = new node(m-1, false);
        new_root->get_pointers()[0] = root;
        split_child_and_insert(new_root, 0, root, key);
        root = new_root;
    }
    else {
        // root isn't full, so insert into root
        insert_not_full(root, key);
    }
}

void tree::insert_not_full(node* root, int key) {
    // insert function helper function
    // insert key in root (root must not be full)

    if (root->is_leaf()) {
        // if root is a leaf, then insert key
        int i;
        for (i=root->get_keys_used()-1; i>=0 && root->get_keys()[i]>key; i--) {root->get_keys()[i+1] = root->get_keys()[i];}
        root->get_keys()[i+1] = key;
        root->increment_keys_used();
    }
    else {
        // otherwise, insert key into a child
        int i;
        for (i=root->get_keys_used()-1; i>=0 && root->get_keys()[i]>key; i--);
        if (root->get_pointers()[i+1]->get_keys_used()==root->get_pointers()[i+1]->get_max_keys()) {
            // child is full, so split child and insert
            split_child_and_insert(root, i+1, root->get_pointers()[i+1], key);
        }
        else {
            // child is not full, so recursively insert
            insert_not_full(root->get_pointers()[i+1], key);
        }
    }
}

void tree::split_child_and_insert(node* root, int i, node* child, int key) {
    // insert function helper function
    // split child of root (assume child is full)

    // create new child node
    node* new_child = new node(m-1, child->is_leaf());
    new_child->set_keys_used((m-1)/2);

    // copy keys
    for (int j=0; j<m/2; j++) {
        new_child->get_keys()[j] = child->get_keys()[j+m/2];
    }

    // copy children if child isn't a leaf node
    if (!child->is_leaf()) {
        for (int j=0; j<=m/2; j++) {
            new_child->get_pointers()[j] = child->get_pointers()[j+m/2];
        }
    }
    child->set_keys_used(m/2);

    // shift keys and children of root
    for (int j=root->get_keys_used(); j>=i; j--) {
        root->get_keys()[j] = root->get_keys()[j-1];
        root->get_pointers()[j+1] = root->get_pointers()[j];
    }
    root->increment_keys_used();

    // insert new child into root
    root->get_pointers()[i+1] = new_child;

    // insert a key into root
    if (key>child->get_keys()[child->get_keys_used()-1] && key<new_child->get_keys()[0]) {
        // key is the median
        root->get_keys()[i] = key;
    }
    else if (key<new_child->get_keys()[0]) {
        // key goes in child, so move child's key to root and insert key in child
        root->get_keys()[i] = child->get_keys()[child->get_keys_used()-1];
        child->decrement_keys_used();
        insert_not_full(child, key);
    }
    else {
        // key goes in new_child
        root->get_keys()[i] = new_child->get_keys()[0];
        for (int j=0; j<new_child->get_keys_used(); j++) {new_child->get_keys()[j] = new_child->get_keys()[j+1];}
        for (int j=0; j<new_child->get_keys_used()+1; j++) {new_child->get_pointers()[j] = new_child->get_pointers()[j+1];}
        new_child->decrement_keys_used();
        insert_not_full(new_child, key);
    }
}

void tree::delete_key(int key) {
    // deletes key from tree
    if (root) {
        delete_key_from_node(root, key);
        if (root->get_keys_used()==0) {
            node* temp = root;
            if (root->get_pointers()[0]) {root = root->get_pointers()[0];}
            else {root = nullptr;}
            delete temp;
        }
    }
}

void tree::delete_key_from_node(node* root, int key) {
    // delete function helper function

    if (!root) {return;}

    int i;
    for (i=0; i<root->get_keys_used() && root->get_keys()[i]<key; i++);
    if (i<root->get_keys_used() && root->get_keys()[i]==key) {
        // root contains key
        if (root->is_leaf()) {
            // root is a leaf node, so simply delete key
            for (; i<root->get_keys_used(); i++) {root->get_keys()[i] = root->get_keys()[i+1];}
            root->decrement_keys_used();
        }
        else {
            // root is an internal node
            if (root->get_pointers()[i]->get_keys_used() > (m-1)/2) {
                // attempt to swap with predecessor
                node* ptr = root->get_pointers()[i];
                while (!ptr->is_leaf()) {ptr = ptr->get_pointers()[ptr->get_keys_used()];}
                int predecessor = ptr->get_keys()[ptr->get_keys_used()-1];
                root->get_keys()[i] = predecessor;
                delete_key_from_node(root->get_pointers()[i], predecessor);
            }
            else if (root->get_pointers()[i+1]->get_keys_used() > (m-1)/2) {
                // attempt to swap with successor
                node* ptr = root->get_pointers()[i+1];
                while (!ptr->is_leaf()) {ptr = ptr->get_pointers()[0];}
                int successor = ptr->get_keys()[0];
                root->get_keys()[i] = successor;
                delete_key_from_node(root->get_pointers()[i+1], successor);
            }
            else {
                // merge left and right children

                // first, swap with predecessor and delete so that merge does not overflow
                node* ptr = root->get_pointers()[i];
                while (!ptr->is_leaf()) {ptr = ptr->get_pointers()[ptr->get_keys_used()];}
                int predecessor = ptr->get_keys()[ptr->get_keys_used()-1];
                root->get_keys()[i] = predecessor;
                delete_key_from_node(root->get_pointers()[i], predecessor);

                // then, merge children
                merge_children(root, i);
            }
        }
    }
    else {
        // recursively delete key from child
        delete_key_from_node(root->get_pointers()[i], key);
    }

    // fix children that don't have enough keys
    if (!root->is_leaf() && root->get_pointers()[i]->get_keys_used() < (m-1)/2) {
        node* child = root->get_pointers()[i];

        if (i>0 && root->get_pointers()[i-1]->get_keys_used() > (m-1)/2) {
            // attempt to borrow from left sibling

            node* sibling = root->get_pointers()[i-1];
            // shift keys and pointers right to make room
            for (int j=child->get_keys_used(); j>0; j--) {
                child->get_keys()[j] = child->get_keys()[j-1];
                child->get_pointers()[j+1] = child->get_pointers()[j];
            }
            child->increment_keys_used();
            // copy data into child
            child->get_keys()[0] = root->get_keys()[i-1];
            child->get_pointers()[0] = sibling->get_pointers()[sibling->get_keys_used()];
            root->get_keys()[i-1] = sibling->get_keys()[sibling->get_keys_used()-1];
            sibling->decrement_keys_used();
        }
        else if (i<root->get_keys_used() && root->get_pointers()[i+1]->get_keys_used() > (m-1)/2) {
            // attempt to borrow from right sibling

            node* sibling = root->get_pointers()[i+1];
            // copy data into child
            child->get_keys()[child->get_keys_used()] = root->get_keys()[i];
            child->get_pointers()[child->get_keys_used()+1] = sibling->get_pointers()[0];
            root->get_keys()[i] = sibling->get_keys()[0];
            child->increment_keys_used();
            sibling->decrement_keys_used();
            // shift keys and pointers down in sibling
            sibling->get_pointers()[0] = sibling->get_pointers()[1];
            for (int j=0; j<sibling->get_keys_used(); j++) {
                sibling->get_keys()[j] = sibling->get_keys()[j+1];
                sibling->get_pointers()[j+1] = sibling->get_pointers()[j+2];
            }
        }
        else {
            // merge left and right children
            merge_children(root, i);
        }
    }
}

void tree::merge_children(node* root, int i) {
    // merge child at i with its sibling
    // prefer right sibling, but if no right sibling then left sibling
    // children must have at most (m-1)/2 keys

    // decrement i if merging rightmost child
    if (i==root->get_keys_used()) {i--;}

    node* child1 = root->get_pointers()[i], *child2 = root->get_pointers()[i+1];
    child1->get_keys()[child1->get_keys_used()] = root->get_keys()[i];
    child1->get_pointers()[child1->get_keys_used()+1] = child2->get_pointers()[0];
    for (int j=0; j<child2->get_keys_used(); j++) {
        child1->get_keys()[child1->get_keys_used()+j+1] = child2->get_keys()[j];
        child1->get_pointers()[child1->get_keys_used()+j+2] = child2->get_pointers()[j+1];
    }
    child1->set_keys_used(child1->get_keys_used()+child2->get_keys_used()+1);

    root->decrement_keys_used();
    for (int j=i; j<root->get_keys_used(); j++) {
        root->get_keys()[j] = root->get_keys()[j+1];
        root->get_pointers()[j+1] = root->get_pointers()[j+2];
    }
}

void tree::copy_tree(node* root) {
    // copy constructor helper function
    if (root) {
        for (int i=0; i<root->get_keys_used(); i++) {
            copy_tree(root->get_pointers()[i]);
            insert_key(root->get_keys()[i]);
        }
        if (root->get_keys_used()>0) {copy_tree(root->get_pointers()[root->get_keys_used()]);}
    }
}

void tree::destructor(node* root) {
    if (root) {
        for (int i=0; i<root->get_keys_used()+1; i++) {
            destructor(root->get_pointers()[i]);
        }
        delete root;
    }
}

bool tree::contains_key(int key) {
    // returns if tree contains key
    node* ptr = root;
    while (ptr) {
        int i;
        for (i=0; i<ptr->get_keys_used() && ptr->get_keys()[i]<key; i++);
        if (i<ptr->get_keys_used() && ptr->get_keys()[i]==key) {return true;}
        else {ptr = ptr->get_pointers()[i];}
    }
    return false;
}

void tree::print_inorder(node* root) {
    // print root with inorder traversal
    if (root) {
        std::cout<<"[ ";
        for (int i=0; i<root->get_keys_used(); i++) {
            print_inorder(root->get_pointers()[i]);
            std::cout<<root->get_keys()[i]<<" ";
        }
        print_inorder(root->get_pointers()[root->get_keys_used()]);
        std::cout<<"] ";
    }
}

void tree::print(node* root) {
    // print function helper function
    if (root) {
        for (int i=0; i<root->get_keys_used(); i++) {
            print(root->get_pointers()[i]);
            std::cout<<root->get_keys()[i]<<" ";
            if (!root->is_leaf()) {std::cout<<std::endl;}
        }
        print(root->get_pointers()[root->get_keys_used()]);
        if (root->is_leaf()) {std::cout<<std::endl;}
    }
}

void tree::print() {
    print(root);
}