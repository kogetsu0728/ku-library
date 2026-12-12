#pragma once

#include <utility>
#include <vector>

/**
 * @brief Union Find
 */
class UnionFind {
  private:
    int component_count;
    std::vector<int> parent_or_size;

  public:
    UnionFind() : UnionFind(0) {}
    UnionFind(int n)
        : component_count(n), parent_or_size(n, -1) {}

    int size() const {
        return component_count;
    }

    int size(int x) {
        return -parent_or_size[leader(x)];
    }

    int leader(int x) {
        if (parent_or_size[x] < 0) {
            return x;
        }
        return parent_or_size[x] = leader(parent_or_size[x]);
    }

    bool same(int x, int y) {
        return leader(x) == leader(y);
    }

    bool merge(int x, int y) {
        x = leader(x);
        y = leader(y);
        if (x == y) {
            return false;
        }

        if (parent_or_size[x] > parent_or_size[y]) {
            std::swap(x, y);
        }

        component_count--;
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;

        return true;
    }

    std::vector<std::vector<int>> groups() {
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
