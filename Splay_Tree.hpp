#pragma once

#include "ADS_metrics.hpp"
#include <cstddef>

struct Node {
    int key, value;
    Node* left{nullptr};
    Node* right{nullptr};
    Node* parent{nullptr};

    Node(int key, int value) noexcept : key(key), value(value) {}

    // Each node instance must remain unique and stable, therefore we disallow
    // copying and moving it.
    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;
    Node(const Node&&) = delete;
    Node& operator=(const Node&&) = delete;
};

class SearchTree {
public:
    SearchTree() noexcept : root(nullptr) {}
    ~SearchTree() noexcept { this->clear(); }

    void insert(int key, int value, heritage::TreeMetrics& m);
    // TODO: const is not compatible with splaying
    bool find(int key, int& out, heritage::TreeMetrics& m) const;
    void inorder(int *out_buf, std::size_t cap) const;
    void clear() noexcept;
private:
    Node* root;
};
