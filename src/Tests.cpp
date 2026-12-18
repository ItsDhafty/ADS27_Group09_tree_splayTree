#include "ADS_metrics.hpp"
#include <iostream>
#include <vector>

#define SPLAY_TREE_TEST
#include "Splay_Tree.hpp"

using heritage::TreeMetrics;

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
    TreeMetrics tm{};
    t.insert(1, 1, tm);

    SearchTree expected = new Node(1, 1);

    CHECK(t == expected);
    CHECK(tm.node_allocs == 1);
    CHECK(tm.rotations == 0);
}

TEST(insert_in_order) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 1, tm);
    t.insert(2, 2, tm);
    t.insert(3, 3, tm);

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
    CHECK(tm.node_allocs == 3);
    CHECK(tm.rotations == 0);
}

TEST(insert_reverse_order) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(3, 3, tm);
    t.insert(2, 2, tm);
    t.insert(1, 1, tm);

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
    CHECK(tm.node_allocs == 3);
    CHECK(tm.rotations == 0);
}

TEST(change_value) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 1, tm);
    t.insert(1, 2, tm);

    SearchTree expected = new Node(1, 2);

    CHECK(t == expected);
    CHECK(tm.node_allocs == 1);
}

TEST(remove_from_empty) {
    SearchTree t{};
    TreeMetrics tm{};

    int dummy;
    CHECK(!t.remove(1, dummy, tm));
}

TEST(remove_only_root) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 2, tm);
    int out;
    CHECK(t.remove(1, out, tm));
    CHECK(out == 2);
    CHECK(t.root == nullptr);
}

TEST(remove_root_with_children) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 1, tm);
    t.insert(3, 3, tm);
    t.insert(2, 2, tm);

    if (CHECK(t.root->key == 2)) {
        int out;
        CHECK(t.remove(2, out, tm));
        CHECK(out == 2);
    }
}

TEST(remove_leaf) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 1, tm);
    t.insert(3, 3, tm);
    t.insert(2, 2, tm);

    int out;
    CHECK(t.remove(3, out, tm));
    CHECK(out == 3);
}

TEST(join_both_empty) {
    SearchTree t1{};
    SearchTree t2{};
    TreeMetrics tm{};

    SearchTree result = SearchTree::join(t1, t2, tm);
    CHECK(result == SearchTree{});
}

TEST(join_one_empty) {
    SearchTree full1{};
    TreeMetrics tm{};

    full1.insert(1, 1, tm);
    full1.insert(3, 3, tm);
    full1.insert(2, 2, tm);
    SearchTree full2 = full1;
    SearchTree empty{};
    int buf[3];

    SearchTree empty_left = SearchTree::join(empty, full1, tm);
    empty_left.inorder(buf, 3);
    CHECK(buf[0] == 1);
    CHECK(buf[1] == 2);
    CHECK(buf[2] == 3);
    CHECK(full1 == empty);

    SearchTree empty_right = SearchTree::join(full2, empty, tm);
    empty_right.inorder(buf, 3);
    CHECK(buf[0] == 1);
    CHECK(buf[1] == 2);
    CHECK(buf[2] == 3);
    CHECK(full2 == empty);
}

TEST(join_trees) {
    SearchTree left{};
    TreeMetrics tm{};

    left.insert(3, 3, tm);
    left.insert(2, 2, tm);
    left.insert(1, 1, tm);
    SearchTree right{};
    left.insert(4, 4, tm);
    left.insert(5, 5, tm);
    left.insert(6, 6, tm);

    SearchTree result = SearchTree::join(left, right, tm);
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
    TreeMetrics tm{};

    auto [l, r] = t.split(1, tm);

    CHECK(l == SearchTree{});
    CHECK(r == SearchTree{});
}

TEST(split_min_value) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 1, tm);
    t.insert(3, 3, tm);
    t.insert(2, 2, tm);

    auto [l, r] = t.split(1, tm);

    SearchTree expectedL = new Node(1, 1);
    SearchTree expectedR = new Node(2, 2, nullptr, new Node(3, 3));

    CHECK(l == expectedL);
    CHECK(r == expectedR);
}

TEST(split_mid_value) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 1, tm);
    t.insert(3, 3, tm);
    t.insert(2, 2, tm);

    auto [l, r] = t.split(2, tm);

    SearchTree expectedL = new Node(2, 2, new Node(1, 1), nullptr);
    SearchTree expectedR = new Node(3, 3);

    CHECK(l == expectedL);
    CHECK(r == expectedR);
}

TEST(split_max_value) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 1, tm);
    t.insert(3, 3, tm);
    t.insert(2, 2, tm);

    auto [l, r] = t.split(3, tm);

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
    TreeMetrics tm{};

    int out;
    bool found = t.find(1, out, tm);

    CHECK(!found);
    CHECK(tm.key_compares == 0);
    CHECK(tm.rotations == 0);
}

TEST(find_root) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 4, tm);
    t.insert(3, 6, tm);
    t.insert(2, 5, tm);
    tm.reset();

    int out;
    bool found = t.find(2, out, tm);

    CHECK(found);
    CHECK(out == 5);
    CHECK(tm.key_compares == 1);
    CHECK(tm.rotations == 0);
}

TEST(find_non_existant) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 4, tm);
    t.insert(3, 6, tm);
    t.insert(2, 5, tm);
    tm.reset();

    int out;
    bool found = t.find(4, out, tm);

    CHECK(!found);
    CHECK(tm.key_compares == 4);
    CHECK(tm.rotations == 1);
}

TEST(find_min) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 4, tm);
    t.insert(3, 6, tm);
    t.insert(2, 5, tm);
    tm.reset();

    int out;
    bool found = t.find(1, out, tm);

    CHECK(found);
    CHECK(out == 4);
    CHECK(tm.key_compares == 3);
    CHECK(tm.rotations == 1);
}

TEST(find_max) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 4, tm);
    t.insert(3, 6, tm);
    t.insert(2, 5, tm);
    tm.reset();

    int out;
    bool found = t.find(3, out, tm);

    CHECK(found);
    CHECK(out == 6);
    CHECK(tm.key_compares == 3);
    CHECK(tm.rotations == 1);
}

TEST(inorder) {
    SearchTree t{};
    TreeMetrics tm{};

    constexpr int size = 100;

    for (int i = 0; i < size; i++) {
        int v = (i + 50) % size;
        t.insert(v, v, tm);
    }

    int buf[size];
    t.inorder(buf, sizeof(buf) / sizeof(*buf));

    for (int i = 0; i < size; i++) {
        CHECK(buf[i] == i);
    }
}

TEST(size_empty) {
    SearchTree t{};
    CHECK(t.size() == 0);
}

TEST(size_full) {
    SearchTree t{};
    TreeMetrics tm{};

    t.insert(1, 1, tm);
    t.insert(3, 3, tm);
    t.insert(2, 2, tm);

    CHECK(t.size() == 3);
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
