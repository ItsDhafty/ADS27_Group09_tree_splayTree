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

TEST(equality_of_empty) {
    SearchTree t1{};
    SearchTree t2{};
    CHECK(t1 == t2);
}

TEST(equality) {
    SearchTree t1 = new Node(
        4, 14,
        new Node(
            2, 12,
            new Node(
                1, 11,
                new Node(0, 10),
                nullptr
            ),
            new Node(3, 13)
        ),
        new Node(
            7, 17,
            new Node(
                5, 15,
                nullptr,
                new Node(6, 16)
            ),
            new Node(8, 18)
        )
    );

    SearchTree t2 = new Node(
        4, 14,
        new Node(
            2, 12,
            new Node(
                1, 11,
                new Node(0, 10),
                nullptr
            ),
            new Node(3, 13)
        ),
        new Node(
            7, 17,
            new Node(
                5, 15,
                nullptr,
                new Node(6, 16)
            ),
            new Node(8, 18)
        )
    );

    CHECK(t1 == t2);
}

TEST(copy_of_empty) {
    SearchTree t{};
    SearchTree copy = t;
    CHECK(copy == t);
}

TEST(copy_constructor) {
    SearchTree t = new Node(
        4, 14,
        new Node(
            2, 12,
            new Node(
                1, 11,
                new Node(0, 10),
                nullptr
            ),
            new Node(3, 13)
        ),
        new Node(
            7, 17,
            new Node(
                5, 15,
                nullptr,
                new Node(6, 16)
            ),
            new Node(8, 18)
        )
    );

    SearchTree copy = t;
    CHECK(copy == t);
}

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

TEST(join_both_empty) {
    SearchTree t1{};
    SearchTree t2{};

    SearchTree result = SearchTree::join(t1, t2, htm);
    CHECK(result == SearchTree{});
}

TEST(join_one_empty) {
    SearchTree full1{};
    full1.insert(1, 1, htm);
    full1.insert(3, 3, htm);
    full1.insert(2, 2, htm);
    SearchTree full2 = full1;
    SearchTree empty{};
    int buf[3];

    SearchTree empty_left = SearchTree::join(empty, full1, htm);
    empty_left.inorder(buf, 3);
    CHECK(buf[0] == 1);
    CHECK(buf[1] == 2);
    CHECK(buf[2] == 3);
    CHECK(full1 == empty);

    SearchTree empty_right = SearchTree::join(full2, empty, htm);
    empty_right.inorder(buf, 3);
    CHECK(buf[0] == 1);
    CHECK(buf[1] == 2);
    CHECK(buf[2] == 3);
    CHECK(full2 == empty);
}

TEST(join_trees) {
    SearchTree left{};
    left.insert(3, 3, htm);
    left.insert(2, 2, htm);
    left.insert(1, 1, htm);
    SearchTree right{};
    left.insert(4, 4, htm);
    left.insert(5, 5, htm);
    left.insert(6, 6, htm);

    SearchTree result = SearchTree::join(left, right, htm);
    int buf[6];
    result.inorder(buf, 6);
    CHECK(buf[0] == 1);
    CHECK(buf[1] == 2);
    CHECK(buf[2] == 3);
    CHECK(buf[3] == 4);
    CHECK(buf[4] == 5);
    CHECK(buf[5] == 6);

    CHECK(left == SearchTree{});
    CHECK(right == SearchTree{});
}

TEST(split_empty) {
    SearchTree t{};
    auto [l, r] = t.split(1, htm);

    CHECK(l == SearchTree{});
    CHECK(r == SearchTree{});
}

TEST(split_min_value) {
    SearchTree t{};
    t.insert(1, 1, htm);
    t.insert(3, 3, htm);
    t.insert(2, 2, htm);

    auto [l, r] = t.split(1, htm);

    SearchTree expectedL = new Node(1, 1);
    SearchTree expectedR = new Node(2, 2, nullptr, new Node(3, 3));

    CHECK(l == expectedL);
    CHECK(r == expectedR);
}

TEST(split_mid_value) {
    SearchTree t{};
    t.insert(1, 1, htm);
    t.insert(3, 3, htm);
    t.insert(2, 2, htm);

    auto [l, r] = t.split(2, htm);

    SearchTree expectedL = new Node(2, 2, new Node(1, 1), nullptr);
    SearchTree expectedR = new Node(3, 3);

    CHECK(l == expectedL);
    CHECK(r == expectedR);
}

TEST(split_max_value) {
    SearchTree t{};
    t.insert(1, 1, htm);
    t.insert(3, 3, htm);
    t.insert(2, 2, htm);

    auto [l, r] = t.split(3, htm);

    SearchTree expectedL = new Node(
        3, 3,
        new Node(
            2, 2,
            new Node(1, 1),
            nullptr
        ),
        nullptr
    );
    SearchTree expectedR{};

    CHECK(l == expectedL);
    CHECK(r == expectedR);
}

TEST(find_in_empty) {
    SearchTree t{};
    int out;
    bool found = t.find(1, out, htm);

    CHECK(!found);
}

TEST(find_root) {
    SearchTree t{};
    t.insert(1, 4, htm);
    t.insert(3, 6, htm);
    t.insert(2, 5, htm);

    int out;
    bool found = t.find(2, out, htm);

    CHECK(found);
    CHECK(out == 5);
}

TEST(find_non_existant) {
    SearchTree t{};
    t.insert(1, 4, htm);
    t.insert(3, 6, htm);
    t.insert(2, 5, htm);

    int out;
    bool found = t.find(4, out, htm);
    CHECK(!found);
}

TEST(find_min) {
    SearchTree t{};
    t.insert(1, 4, htm);
    t.insert(3, 6, htm);
    t.insert(2, 5, htm);

    int out;
    bool found = t.find(1, out, htm);

    CHECK(found);
    CHECK(out == 4);
}

TEST(find_max) {
    SearchTree t{};
    t.insert(1, 4, htm);
    t.insert(3, 6, htm);
    t.insert(2, 5, htm);

    int out;
    bool found = t.find(3, out, htm);

    CHECK(found);
    CHECK(out == 6);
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
