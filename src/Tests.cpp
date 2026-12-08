#include <iostream>
#include <vector>

#define SPLAY_TREE_TEST
#include "Splay_Tree.hpp"

#define TEST(name) void name(); AddTest test_##name(#name, name); void name()
#define CHECK(expr) testCheck((expr), #expr, __LINE__)

struct Test {
    const char *name;
    void (*callback)();
};

std::vector<Test> tests{};

struct AddTest {
    AddTest(const char *name, void (*callback)()) {
        tests.push_back(Test { name, callback });
    }
};

bool testCheck(bool expr, const char* exprStr, int line);
bool failed = false;

static heritage::TreeMetrics htm{};

bool tree_eq(Node* root1, Node* root2);

/*********************************** Tests ************************************/

TEST(insert_from_empty) {
    SearchTree t{};
    t.insert(1, 1, htm);

    Node* expected = new Node(1, 1);

    CHECK(tree_eq(expected, t.root));
}

TEST(insert_in_order) {
    SearchTree t{};
    t.insert(1, 1, htm);
    t.insert(2, 2, htm);
    t.insert(3, 3, htm);

    Node* expected = new Node(
        3, 3,
        new Node(
            2, 2,
            new Node(1, 1),
            nullptr
        ),
        nullptr
    );

    CHECK(tree_eq(expected, t.root));
}

TEST(insert_reverse_order) {
    SearchTree t{};
    t.insert(3, 3, htm);
    t.insert(2, 2, htm);
    t.insert(1, 1, htm);

    Node* expected = new Node(
        1, 1,
        nullptr,
        new Node(
            2, 2,
            nullptr,
            new Node(3, 3)
        )
    );

    CHECK(tree_eq(expected, t.root));
}

TEST(change_value) {
    SearchTree t{};
    t.insert(1, 1, htm);
    t.insert(1, 2, htm);

    Node* expected = new Node(1, 2);

    CHECK(tree_eq(expected, t.root));
}

TEST(remove_from_empty) {
    SearchTree t{};
    int dummy;
    CHECK(!t.remove(1, dummy, htm));
}

TEST(remove_only_root) {
    SearchTree t{};
    t.insert(1, 2, htm);
    int out;
    CHECK(t.remove(1, out, htm));
    CHECK(out == 2);
    CHECK(t.root == nullptr);
}

TEST(remove_root_with_children) {
    SearchTree t{};
    t.insert(1, 1, htm);
    t.insert(3, 3, htm);
    t.insert(2, 2, htm);

    if (CHECK(t.root->key == 2)) {
        int out;
        CHECK(t.remove(2, out, htm));
        CHECK(out == 2);
    }
}

TEST(remove_leaf) {
    SearchTree t{};
    t.insert(1, 1, htm);
    t.insert(3, 3, htm);
    t.insert(2, 2, htm);

    int out;
    CHECK(t.remove(3, out, htm));
    CHECK(out == 3);
}

/************************ Test utility implementation *************************/

bool tree_eq(Node* root1, Node* root2) {
    if (root1 == nullptr || root2 == nullptr) {
        return root1 == root2;
    }
    return root1->key == root2->key
        && root1->value == root2->value
        && tree_eq(root1->left, root2->left)
        && tree_eq(root1->right, root2->right);
}

bool testCheck(bool expr, const char* exprStr, int line) {
    if (expr) return true;
    std::cerr << "  Check failed (line " << line << "): "
              << exprStr << std::endl;
    failed = true;
    return false;
}

int main() {
    int passed_count = 0;
    for (Test &t : tests) {
        failed = false;
        std::cerr << "Running " << t.name << "..." << std::endl;
        t.callback();
        if (!failed) passed_count++;
    }
    std::cerr << "*****************************\n";
    std::cerr << "Passed " << passed_count << '/' << tests.size()
              << " tests." << std::endl;
}
