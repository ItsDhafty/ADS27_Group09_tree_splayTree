#pragma once

#include <cstddef>
#include "ADS_metrics.hpp"

struct Node {
    int key, value;
    Node* left{nullptr};
    Node* right{nullptr};
    Node* parent{nullptr};

    Node(int key, int value) noexcept : key(key), value(value) {}
    Node(int key, int value, Node *left, Node *right) noexcept
    : key(key), value(value), left(left), right(right) {
        if (left)  left->parent  = this;
        if (right) right->parent = this;
    }
    ~Node() {
        if (left)  left->parent  = nullptr;
        if (right) right->parent = nullptr;
    }

    // Each node instance must remain unique and stable, therefore we disallow
    // copying and moving.
    Node(Node&) = delete;
    Node& operator=(Node&) = delete;
    Node(Node&&) = delete;
    Node& operator=(Node&&) = delete;

    void set_left(Node* l) {
        left = l;
        if (l != nullptr) l->parent = this;
    }
    void set_right(Node* r) {
        right = r;
        if (r != nullptr) r->parent = this;
    }
};

class SearchTree {
public:
    SearchTree() noexcept : root(nullptr) {}

    // Disallow copying but allow moving.

    SearchTree(SearchTree&) = delete;
    SearchTree& operator=(SearchTree&) = delete;

    SearchTree(SearchTree&& t) { root = t.move_root(); }
    SearchTree& operator=(SearchTree&& t) {
        clear();
        root = t.move_root();
        return *this;
    }

    ~SearchTree() noexcept { clear(); }

    // Insert a node containing `key` and `value`, if `key` is already in the
    // tree the value is changed.
    void insert(int key, int value, heritage::TreeMetrics& m);
    // Remove the node with key equal to `key`. If the node existed populate
    // `out` with its value and return `true`, otherwise return `false`.
    bool remove(int key, int& out, heritage::TreeMetrics &m);

    // Create a new `SearchTree` by joining `l` and `r`, assumes that the
    // smallest element in `r` is greater than the largest element in `l`.
    static SearchTree join(SearchTree l, SearchTree r, heritage::TreeMetrics& m);
    // Split a `SearchTree` where the left tree (first item in the pair)
    // contains all the nodes less than or equal to `pivot` and the right tree
    // contains the others.
    // The original tree is cleared.
    std::pair<SearchTree, SearchTree> split(int pivot, heritage::TreeMetrics& m);

    // Access the node with key equal to `key`. If the node exists populate
    // `out` with its value and return `true`, otherwise return `false`.
    bool find(int key, int& out, heritage::TreeMetrics& m);
    // Fill a buffer with the keys in the tree in increasing order. Return the
    // total number of nodes of the tree.
    std::size_t inorder(int* out_buf, std::size_t cap) const;
    // Remove all nodes from the tree.
    void clear() noexcept;

    void display_tree();

#ifndef SPLAY_TREE_TEST
private:
#endif

    Node* root;
    SearchTree(Node *root) : root(root) {}

    // Fill a buffer in order with root `r`.
    static std::size_t inorder_part(Node* r, int* out_buf, std::size_t cap);

    // Destroy a node.
    static void destroy_tree_nodes(Node*& n);

    // Splay at node `x`.
    void splay(Node* x, heritage::TreeMetrics& m);

    Node* max() const; // Get the node with the greates key.
    Node* min() const; // Get the node with the smallest key.

    Node* move_root();

    // Rotate the edge joining `y` to its right child.
    static void rot_left(Node* y, heritage::TreeMetrics& m);
    // Rotate the edge joining `y` to its left child.
    static void rot_right(Node* y, heritage::TreeMetrics& m);

    // In the original paper the parent, left, and right child of the null node
    // are also null, these utility functions behave as described in the paper.

    static Node* parent(Node* n);
    static Node* left(Node* n);
    static Node* right(Node* n);

    static Node* grandpa(Node* n); // parent(parent(n));

    static void display_node(Node* n, int indent);
};
