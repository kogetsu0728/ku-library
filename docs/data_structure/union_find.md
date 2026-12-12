---
title: Union Find
documentation_of: ../../data_structure/union_find.hpp
---

## 概要

頂点の連結成分を管理する．頂点は `0` から `n-1`．成分ごとに値を集約する場合は `CommMonoidUnionFind` を使う．

## コンストラクタと操作

```cpp
UnionFind uf(n);
```

### `size()`

連結成分数を返す．

### `size(x)`

`x` を含む成分の頂点数を返す．

### `leader(x)` / `same(x, y)`

`leader(x)` は `x` の成分の代表元を返す．`same(x, y)` は2頂点が同じ成分に属するとき `true` を返す．

### `merge(x, y)`

`x` と `y` の成分を併合し，新たに併合した場合は `true` を返す．

### `groups()`

成分ごとの頂点一覧を返す．

`groups()` は $O(n\alpha(n))$，`size()` は $O(1)$，その他の操作は償却 $O(\alpha(n))$．
