#include <cassert>
#include "Splay_Tree.hpp"

using namespace heritage;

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
static bool node_eq(Node* root1, Node* root2);
static std::size_t inorder_nodes(Node* r, int* out_buf, std::size_t cap);

SearchTree::SearchTree(const SearchTree& t) {
    if (t.root == nullptr) {
        root = nullptr;
        return;
    }

    root = new Node(t.root->key, t.root->value);
    Node* dst = root;
    Node* src = t.root;

    while (true) {
        if (src->left && !dst->left) {
            dst->set_left(new Node(src->left->key, src->left->value));
            src = src->left;
            dst = dst->left;
        } else if (src->right && !dst->right) {
            dst->set_right(new Node(src->right->key, src->right->value));
            src = src->right;
            dst = dst->right;
        } else if (src->parent) {
            src = src->parent;
            dst = dst->parent;
        } else {
            break;
        }
    }
}

SearchTree& SearchTree::operator=(const SearchTree& t) {
    SearchTree newTree(t);
    clear();
    root = newTree.move_root();
    return *this;
}

bool SearchTree::operator==(const SearchTree& t) const {
    return node_eq(root, t.root);
}

void SearchTree::insert(int key, int value, TreeMetrics& m) {
    auto [l, r] = split(key, m);

    m.key_compares++;
    if (l.root != nullptr && l.root->key == key) {
        l.root->value = value;
    } else {
        Node* new_root = new Node(key, value);
        m.node_allocs++;

        new_root->set_left(l.move_root());
        l.root = new_root;
    }

    root = l.move_root();
    root->set_right(r.move_root());
}

bool SearchTree::remove(int key, int& out, TreeMetrics &m) {
    if (root == nullptr) return false;

    //m.key_compares++;   find() already counts all key comparisons
    if (!find(key, out, m)) {
        return false;
    }

    SearchTree l = left(root);
    SearchTree r = right(root);
    delete root;
    SearchTree new_tree = join(l, r, m);
    root = new_tree.move_root();
    return true;
}

SearchTree SearchTree::join(SearchTree& l, SearchTree& r, TreeMetrics& m) {
    if (l.root == nullptr) {
        return SearchTree{std::move(r)};
    }
    l.splay(l.max(), m);
    SearchTree res = std::move(l);
    res.root->set_right(r.move_root());
    return res;
}

std::pair<SearchTree, SearchTree> SearchTree::split(int pivot, TreeMetrics& m) {
    if (root == nullptr) {
        return { SearchTree{}, SearchTree{} };
    }

    int val;
    find(pivot, val, m);

    SearchTree l, r;
    m.key_compares++;
    if (root->key <= pivot) {
        l.root = root;
        r.root = root->right;
        l.root->right = nullptr;
        if (r.root != nullptr) {
            r.root->parent = nullptr;
        }
    } else {
        l.root = root->left;
        r.root = root;
        r.root->left = nullptr;
        if (l.root != nullptr) {
            l.root->parent = nullptr;
        }
    }

    root = nullptr;
    return { std::move(l), std::move(r) };
}

bool SearchTree::find(int key, int& out, TreeMetrics& m) {
    Node* node = root;
    bool found = false;
    out = 0;

    size_t depth = 0;

    while (node != nullptr) {
        m.key_compares++;
        if (key == node->key) {
            out = node->value;
            found = true;
            break;
        }

        depth++;
        m.key_compares++;

        if (key < node->key) {
            if (node->left)
                node = node->left;
            else
                break;
        } else {
            if (node->right)
                node = node->right;
            else
                break;
        }
    }

    if (depth > m.max_depth) m.max_depth = depth;
    splay(node, m);
    return found;
}

void SearchTree::inorder(int* out_buf, std::size_t cap) const {
    inorder_nodes(root, out_buf, cap);
}

std::size_t SearchTree::size() const {
    return inorder_nodes(root, nullptr, 0);
}

void SearchTree::clear() noexcept {
    Node *n = root;
    Node *next = nullptr;

    while (n) {
        if (n->left) {
            next = n->left;
            n->left = nullptr;
        } else if (n->right) {
            next = n->right;
            n->right = nullptr;
        } else {
            next = n->parent;
            delete n;
        }
        n = next;
    }

    root = nullptr;
}

void SearchTree::display_tree() {
    display_node(root, 0);
    std::cout << '\n';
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

    root = x;
}

Node* SearchTree::max() const {
    Node* n = root;
    while (right(n) != nullptr) {
        n = n->right;
    }
    return n;
}

Node* SearchTree::min() const {
    Node* n = root;
    while (left(n) != nullptr) {
        n = n->left;
    }
    return n;
}

Node* SearchTree::move_root() {
    Node* r = root;
    root = nullptr;
    return r;
}

static void rot_left(Node* y, TreeMetrics& m) {
    assert(y != nullptr);

    m.rotations++;

    Node* x = right(y);
    Node* z = parent(y);
    if (z != nullptr) {
        if (left(z) == y) {
            z->left = x;
        } else {
            z->right = x;
        }
    }

    y->set_right(x->left);
    x->set_left(y);
    x->parent = z;
}

static void rot_right(Node* y, TreeMetrics& m) {
    assert(y != nullptr);

    m.rotations++;

    Node* x = left(y);
    Node* z = parent(y);
    if (z != nullptr) {
        if (left(z) == y) {
            z->left = x;
        } else {
            z->right = x;
        }
    }

    y->set_left(x->right);
    x->set_right(y);
    x->parent = z;
}

static Node* parent(Node* n) {
    return n == nullptr ? nullptr : n->parent;
}

static Node* left(Node* n) {
    return n == nullptr ? nullptr : n->left;
}

static Node* right(Node* n) {
    return n == nullptr ? nullptr : n->right;
}

static Node* grandpa(Node* n) {
    return parent(parent(n));
}

static void display_node(Node* n, int indent) {
    if (n == nullptr) {
        std::cout << std::string(indent * 2, ' ') << "null\n";
        return;
    }

    if (n->right != nullptr) {
        display_node(n->right, indent + 1);
    }
    std::cout << std::string(indent, ' ')
              << '[' << n->key << ':' << n->value << ']' << '\n';
    if (n->left != nullptr) {
        display_node(n->left, indent + 1);
    }
}

static bool node_eq(Node* root1, Node* root2) {
    if (root1 == nullptr || root2 == nullptr) {
        return root1 == root2;
    }
    return root1->key == root2->key
        && root1->value == root2->value
        && node_eq(root1->left, root2->left)
        && node_eq(root1->right, root2->right);
}

static size_t inorder_nodes(Node* r, int* out_buf, std::size_t cap) {
    if (r == nullptr) {
        return 0;
    }

    size_t len = inorder_nodes(r->left, out_buf, cap);
    // Reached capacity, stop.
    if (len < cap) {
        out_buf[len++] = r->key;
    } else {
        // Avoid underflow in the subtraction but still count all nodes.
        cap = len;
    }

    return len + inorder_nodes(r->right, out_buf + len, cap - len);
}
