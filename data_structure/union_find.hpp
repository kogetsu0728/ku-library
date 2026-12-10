#pragma once

#include <utility>
#include <vector>

namespace _UnionFind {
using S = bool;
inline S op(S a, S b) {
    return a ^ b;
}
inline S e() {
    return false;
}
}  // namespace _UnionFind

/**
 * @brief Union Find
 */
template <class S = _UnionFind::S,
          S (*op)(S, S) = _UnionFind::op,
          S (*e)() = _UnionFind::e>
class UnionFind {
  private:
    int n, comp;
    std::vector<int> par;
    std::vector<S> val;

  public:
    UnionFind() : UnionFind(0) {}
    UnionFind(int _n) : n(_n), comp(_n), par(_n, -1), val(_n, e()) {}

    int size() const { return comp; }

    int size(int x) { return -par[leader(x)]; }

    int leader(int x) {
        if (par[x] < 0) {
            return x;
        }
        return par[x] = leader(par[x]);
    }

    bool same(int x, int y) { return leader(x) == leader(y); }

    bool merge(int x, int y) {
        x = leader(x);
        y = leader(y);
        if (x == y) {
            return false;
        }

        if (par[x] > par[y]) {
            std::swap(x, y);
        }

        comp--;
        par[x] += par[y];
        par[y] = x;
        val[x] = op(val[x], val[y]);

        return true;
    }

    std::vector<std::vector<int>> groups() {
        std::vector<std::vector<int>> mem(n);
        std::vector<std::vector<int>> res;

        for (int i = 0; i < n; ++i) {
            mem[leader(i)].emplace_back(i);
        }

        for (const auto& members : mem) {
            if (!members.empty()) {
                res.emplace_back(members);
            }
        }

        return res;
    }

    void set(int x, S v) {
        val[leader(x)] = v;
    }

    S get(int x) { return val[leader(x)]; }
};
