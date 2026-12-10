#pragma once

#include <array>
#include <stack>
#include <utility>
#include <vector>

/**
 * @brief Rollback Union Find (Rollback付きUnion Find)
 */
class RollbackUnionFind {
  private:
    int component_count;
    std::vector<int> parent_or_size;
    std::stack<std::pair<int, int>> history;

  public:
    RollbackUnionFind() : RollbackUnionFind(0) {}
    RollbackUnionFind(int n)
        : component_count(n), parent_or_size(n, -1) {}

    int size() const {
        return component_count;
    }

    int size(int x) const {
        return -parent_or_size[leader(x)];
    }

    int leader(int x) const {
        if (parent_or_size[x] < 0) {
            return x;
        }

        return leader(parent_or_size[x]);
    }

    bool same(int x, int y) const {
        return leader(x) == leader(y);
    }

    bool merge(int x, int y) {
        x = leader(x);
        y = leader(y);

        history.emplace(x, parent_or_size[x]);
        history.emplace(y, parent_or_size[y]);

        if (x == y) {
            return false;
        }

        if (size(x) < size(y)) {
            std::swap(x, y);
        }

        component_count--;
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;

        return true;
    }

    bool undo() {
        if (history.empty()) {
            return false;
        }

        std::array<int, 2> roots{};
        for (int& root : roots) {
            auto [saved_root, entry] = history.top();
            history.pop();

            root = saved_root;
            parent_or_size[saved_root] = entry;
        }

        if (roots[0] != roots[1]) {
            component_count++;
        }

        return true;
    }

    void snapshot() {
        while (!history.empty()) {
            history.pop();
        }
    }

    void rollback() {
        while (undo())
            ;
    }

    std::vector<std::vector<int>> groups() const {
        const int n = static_cast<int>(parent_or_size.size());
        std::vector<std::vector<int>> members(n);
        std::vector<std::vector<int>> res;

        for (int i = 0; i < n; ++i) {
            members[leader(i)].emplace_back(i);
        }

        for (const auto& group : members) {
            if (!group.empty()) {
                res.emplace_back(group);
            }
        }

        return res;
    }
};
