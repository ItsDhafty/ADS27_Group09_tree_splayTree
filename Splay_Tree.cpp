#include <cassert>
#include "Splay_Tree.hpp"

using namespace heritage;

void SearchTree::insert(int key, int value, TreeMetrics& m) {
    auto [l, r] = split(key, m);

    m.key_compares++;
    if (l.m_root->key == key) {
        l.m_root->value = value;
    } else {
        Node* new_root = new Node(key, value);
        m.node_allocs++;

        new_root->set_left(l.move_root());
        l.m_root = new_root;
    }

    m_root = l.move_root();
    m_root->set_right(r.move_root());
}

bool SearchTree::remove(int key, int& out, TreeMetrics &m) {
    find(key, out, m);

    m.key_compares++;
    if (m_root->key != key) {
        return false;
    }

    SearchTree new_tree = join({left(m_root)}, {right(m_root)}, m);
    m_root = new_tree.move_root();
    return true;
}

SearchTree SearchTree::join(SearchTree l, SearchTree r, TreeMetrics& m) {
    l.splay(l.max(), m);

    assert(l.m_root->key < r.min()->key);

    SearchTree res = std::move(l);

    res.m_root->set_right(r.move_root());

    return res;
}

std::pair<SearchTree, SearchTree> SearchTree::split(int pivot, TreeMetrics& m) {
    int val;
    find(pivot, val, m);
    val = m_root->key;

    SearchTree l, r;
    m.key_compares++;
    if (val <= pivot) {
        l.m_root = m_root;
        r.m_root = m_root->right;
        l.m_root->right = nullptr;
        r.m_root->parent = nullptr;
    } else {
        l.m_root = m_root->left;
        r.m_root = m_root;
        l.m_root->parent = nullptr;
        r.m_root->left = nullptr;
    }

    m_root = nullptr;
    return { std::move(l), std::move(r) };
}

bool SearchTree::find(int key, int& out, TreeMetrics& m) {
    if (m_root == nullptr) {
        return false;
    }

    Node* prev_node = nullptr;
    Node* node = m_root;

    size_t depth = 0;

    while (node != nullptr) {
        m.key_compares++;
        if (key == node->key) {
            splay(node, m);
            out = node->value;
            return true;
        }

        depth++;
        m.key_compares++;
        prev_node = node;

        if (key < node->key) {
            node = node->left;
        } else {
            node = node->right;
        }
    }

    splay(prev_node, m);
    return false;
}

std::size_t SearchTree::inorder_part(Node* r, int* out_buf, std::size_t cap) {
    if (r == nullptr) {
        return 0;
    }

    int len = inorder_part(r->right, out_buf, cap);
    // Reached capacity, stop.
    if (len < cap) {
        out_buf[len++] = r->key;
    } else {
        // Avoid underflow in the subtraction but still count all nodes.
        cap = len;
    }

    return len + inorder_part(r->right, out_buf + len, cap - len);
}

std::size_t SearchTree::inorder(int* out_buf, std::size_t cap) const {
    return inorder_part(m_root, out_buf, cap);
}

void SearchTree::clear() noexcept {
    destroy_tree_nodes(m_root);
}

void SearchTree::destroy_tree_nodes(Node*& n) {
    if (n == nullptr) return;

    destroy_tree_nodes(n->left);
    destroy_tree_nodes(n->right);
    delete n;

    n = nullptr;
}

void SearchTree::rot_left(Node* y, TreeMetrics& m) {
    if (y == nullptr) return;

    m.rotations++;

    Node* x = right(y);
    Node* z = parent(y);
    if (z != nullptr) {
        if (left(z) == y) {
            z->set_left(x);
        } else {
            z->set_right(x);
        }
    }

    y->set_right(x->left);
    x->set_left(y);
}

void SearchTree::rot_right(Node* y, TreeMetrics& m) {
    if (y == nullptr) return;

    m.rotations++;

    Node* x = left(y);
    Node* z = parent(y);
    if (z != nullptr) {
        if (left(z) == y) {
            z->set_left(x);
        } else {
            z->set_right(x);
        }
    }

    y->set_left(x->right);
    x->set_right(y);
}

void SearchTree::splay(Node* x, TreeMetrics& m) {
    while (parent(x) != nullptr) {
        Node* y = x->parent;
        Node* z = grandpa(x);
        if (y->left == x) {
            if (z == nullptr) {        // Zig (left)
                rot_right(y, m);
            } else if (y == z->left) { // Zig-zig (left-left)
                rot_right(z, m);
                rot_right(y, m);
            } else {                   // Zig-zag (right-left)
                rot_right(y, m);
                rot_left(z, m);
            }
        } else { // y->right == x
            if (z == nullptr) {         // Zig (right)
                rot_left(y, m);
            } else if (y == z->right) { // Zig-zig (right-right)
                rot_left(z, m);
                rot_left(y, m);
            } else {                    // Zig-zag (left-right)
                rot_left(y, m);
                rot_right(z, m);
            }
        }
    }

    m_root = x;
}

Node* SearchTree::max() const {
    Node* n = m_root;
    while (right(n) != nullptr) {
        n = n->right;
    }
    return n;
}

Node* SearchTree::min() const {
    Node* n = m_root;
    while (left(n) != nullptr) {
        n = n->left;
    }
    return n;
}

Node* SearchTree::move_root() {
    Node* r = m_root;
    m_root = nullptr;
    return r;
}

Node* SearchTree::parent(Node* n) {
    return n == nullptr ? nullptr : n->parent;
}

Node* SearchTree::left(Node* n) {
    return n == nullptr ? nullptr : n->left;
}

Node* SearchTree::right(Node* n) {
    return n == nullptr ? nullptr : n->right;
}

Node* SearchTree::grandpa(Node* n) {
    return parent(parent(n));
}
