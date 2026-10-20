#include "Splay_Tree.hpp"

void SearchTree::insert(int key, int value, heritage::TreeMetrics& m) {
    (void)key;
    (void)value;
    (void)m;
}

// TODO: const is not compatible with splaying
bool SearchTree::find(int key, int& out, heritage::TreeMetrics& m) const {
    (void)key;
    (void)out;
    (void)m;
    return false;
}

void SearchTree::inorder(int *out_buf, std::size_t cap) const {
    (void)out_buf;
    (void)cap;
}

void SearchTree::clear() noexcept { }
