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
    int n, comp;
    std::vector<int> par, rank;
    std::vector<T> wei;

  public:
    WeightedUnionFind() : WeightedUnionFind(0) {}
    WeightedUnionFind(int _n) : WeightedUnionFind(_n, T(0)) {}
    WeightedUnionFind(int _n, const T& _e)
        : n(_n), comp(_n), par(_n, -1), rank(_n), wei(n, _e) {}

    int size() const { return comp; }
    int size(int x) { return -par[leader(x)]; }

    int leader(int x) {
        if (par[x] < 0) {
            return x;
        }

        int rx = leader(par[x]);
        wei[x] += wei[par[x]];

        return par[x] = rx;
    }

    T weight(int x) {
        leader(x);

        return wei[x];
    }

    bool same(int x, int y) { return leader(x) == leader(y); }

    bool merge(int x, int y, T w) {
        w += weight(x) - weight(y);
        x = leader(x);
        y = leader(y);

        if (x == y) {
            return false;
        }

        if (size(x) < size(y)) {
            std::swap(x, y);
            w = -w;
        }

        if (rank[x] == rank[y]) {
            rank[x]++;
        }

        comp--;
        par[x] += par[y];
        par[y] = x;
        wei[y] = w;

        return true;
    }

    T diff(int x, int y) {
        assert(same(x, y));

        return weight(y) - weight(x);
    }

    std::vector<std::vector<int>> groups() {
        std::vector<std::vector<int>> mem(n);
        std::vector<std::vector<int>> res;

        for (int i = 0; i < n; ++i) {
            mem[leader(i)].push_back(i);
        }

        for (const auto& members : mem) {
            if (!members.empty()) {
                res.push_back(members);
            }
        }

        return res;
    }
};
