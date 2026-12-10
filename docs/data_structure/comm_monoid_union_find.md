---
title: Commutative Monoid Union Find
documentation_of: ../../data_structure/comm_monoid_union_find.hpp
---

## 概要

成分ごとに集約値を持つ Union Find．頂点は `0` から `n-1`．型 `S`，二項演算 `op`，単位元 `e()` は可換モノイドをなすものとする．

## コンストラクタと操作

```cpp
CommMonoidUnionFind<S, op, e> uf(n);
```

各頂点を一つの成分とし，その値を `e()` で初期化する．`size()`，`size(x)`，`leader(x)`，`same(x, y)`，`groups()` は `UnionFind` と同じ意味で使える．

### `merge(x, y)`

成分を併合できたとき，両成分の値を `op` でまとめて `true` を返す．`op` に渡す順序は成分サイズによって変わる．

### `set(x, value)` / `get(x)`

`set(x, value)` は `x` の成分全体の値を上書きする．`get(x)` はその成分の値を返す．
