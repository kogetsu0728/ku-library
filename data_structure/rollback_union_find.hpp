#pragma once

#include <stack>
#include <utility>
#include <vector>

/**
 * @brief Rollback Union Find (Rollback付きUnion Find)
 */
class RollbackUnionFind {
  private:
    int n, comp;
    std::vector<int> par;
    std::stack<std::pair<int, int>> his;

  public:
    RollbackUnionFind() : RollbackUnionFind(0) {}
    RollbackUnionFind(int _n) : n(_n), comp(_n), par(_n, -1), his() {}

    int size() const { return comp; }
    int size(int x) const { return -par[leader(x)]; }

    int leader(int x) const {
        if (par[x] < 0) {
            return x;
        }

        return leader(par[x]);
    }

    bool same(int x, int y) const { return leader(x) == leader(y); }

    bool merge(int x, int y) {
        x = leader(x);
        y = leader(y);

        his.emplace(x, par[x]);
        his.emplace(y, par[y]);

        if (x == y) {
            return false;
        }

        if (size(x) < size(y)) {
            std::swap(x, y);
        }

        comp--;
        par[x] += par[y];
        par[y] = x;

        return true;
    }

    bool undo() {
        if (his.empty()) {
            return false;
        }

        std::vector<int> x(2);
        for (int i = 0; i < 2; ++i) {
            auto [v, p] = his.top();
            his.pop();

            x[i] = v;
            par[v] = p;
        }

        if (x[0] != x[1]) {
            comp++;
        }

        return true;
    }

    void snapshot() {
        while (!his.empty()) {
            his.pop();
        }
    }

    void rollback() {
        while (undo())
            ;
    }

    std::vector<std::vector<int>> groups() const {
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
};
