#pragma once

#include <utility>
#include <vector>

#include "union_find.hpp"

/**
 * @brief Union Find with commutative monoid aggregates
 */
template <class S, S (*op)(S, S), S (*e)()>
class CommMonoidUnionFind : private UnionFind {
  private:
    std::vector<S> values;

  public:
    CommMonoidUnionFind() : CommMonoidUnionFind(0) {}
    CommMonoidUnionFind(int n) : UnionFind(n), values(n, e()) {}

    using UnionFind::groups;
    using UnionFind::leader;
    using UnionFind::same;
    using UnionFind::size;

    bool merge(int x, int y) {
        x = leader(x);
        y = leader(y);
        if (!UnionFind::merge(x, y)) {
            return false;
        }

        if (leader(x) != x) {
            std::swap(x, y);
        }
        values[x] = op(values[x], values[y]);
        return true;
    }

    void set(int x, S value) {
        values[leader(x)] = value;
    }

    S get(int x) {
        return values[leader(x)];
    }
};
