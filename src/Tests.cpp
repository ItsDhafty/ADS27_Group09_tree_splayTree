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

/*********************************** Tests ************************************/

TEST(insert_from_empty) {
    SearchTree t{};
    t.insert(1, 1, htm);

    SearchTree expected = new Node(1, 1);

    CHECK(t == expected);
}

TEST(insert_in_order) {
    SearchTree t{};
    t.insert(1, 1, htm);
    t.insert(2, 2, htm);
    t.insert(3, 3, htm);

    SearchTree expected = new Node(
        3, 3,
        new Node(
            2, 2,
            new Node(1, 1),
            nullptr
        ),
        nullptr
    );

    CHECK(t == expected);
}

TEST(insert_reverse_order) {
    SearchTree t{};
    t.insert(3, 3, htm);
    t.insert(2, 2, htm);
    t.insert(1, 1, htm);

    SearchTree expected = new Node(
        1, 1,
        nullptr,
        new Node(
            2, 2,
            nullptr,
            new Node(3, 3)
        )
    );

    CHECK(t == expected);
}

TEST(change_value) {
    SearchTree t{};
    t.insert(1, 1, htm);
    t.insert(1, 2, htm);

    SearchTree expected = new Node(1, 2);

    CHECK(t == expected);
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
