---
source_file: "tests/stock_test.cpp"
type: "code"
community: "Community 170"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# crossing_cuts()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock_test.cpp]] · [tests/stock_test.cpp:27](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:27)

```cpp
Scene crossing_cuts() {
  graph::Graph g;
  const graph::NodeId root = test::cube(g, 40.0);
  Scene s{process::Stock(g, root), {}, {}};
  s.first = {{{-6, 12, 36}, {46, 12, 36}},
             {{46, 12, 36}, {46, 20, 34}},
             {{46, 20, 34}, {-6, 20, 34}},
             {{20, 30, 50}, {20, 30, 33}}};
  s.second = {
      {{10, -6, 35}, {10, 46, 35}}, {{10, 46, 35}, {30, 46, 37}}, {{30, 46, 37}, {30, -6, 33}}};
  s.stock.cut(sweep::bull_nose(4.0, 1.0, 30.0), s.first);
  s.stock.cut(sweep::ball_end(3.0, 30.0), s.second);
  return s;
}
```
<!-- context:end -->

## Connections
- [[Scene_2]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[stock_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170