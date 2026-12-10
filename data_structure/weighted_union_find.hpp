#pragma once

#include <cassert>
#include <utility>
#include <vector>

/**
 * @brief Weighted Union Find (重み付きUnion Find)
 */
template <class T>
class WeightedUnionFind {
  private:
    int component_count;
    std::vector<int> parent_or_size;
    std::vector<T> weights;

  public:
    WeightedUnionFind() : WeightedUnionFind(0) {}
    WeightedUnionFind(int n) : WeightedUnionFind(n, T(0)) {}
    WeightedUnionFind(int n, const T& zero)
        : component_count(n),
          parent_or_size(n, -1),
          weights(n, zero) {}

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

        const int parent = parent_or_size[x];
        const int root = leader(parent);
        weights[x] += weights[parent];

        return parent_or_size[x] = root;
    }

    T weight(int x) {
        leader(x);

        return weights[x];
    }

    bool same(int x, int y) {
        return leader(x) == leader(y);
    }

    bool merge(int x, int y, T delta) {
        delta += weight(x) - weight(y);
        x = leader(x);
        y = leader(y);

        if (x == y) {
            return false;
        }

        if (size(x) < size(y)) {
            std::swap(x, y);
            delta = -delta;
        }

        component_count--;
        parent_or_size[x] += parent_or_size[y];
        parent_or_size[y] = x;
        weights[y] = delta;

        return true;
    }

    T diff(int x, int y) {
        assert(same(x, y));

        return weight(y) - weight(x);
    }

    std::vector<std::vector<int>> groups() {
        const int n = static_cast<int>(parent_or_size.size());
        std::vector<std::vector<int>> members(n);
        std::vector<std::vector<int>> res;

        for (int i = 0; i < n; ++i) {
            members[leader(i)].push_back(i);
        }

        for (const auto& group : members) {
            if (!group.empty()) {
                res.push_back(group);
            }
        }

        return res;
    }
};
