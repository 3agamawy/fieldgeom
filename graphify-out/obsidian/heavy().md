---
source_file: "tests/budget_test.cpp"
type: "code"
community: "Community 271"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_271
---

# heavy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[budget_test.cpp]] · [tests/budget_test.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/tests/budget_test.cpp:61)

```cpp
const Heavy& heavy() {
  static const Heavy h = [] {
    Heavy out;
    graph::Graph g;
    const graph::NodeId root = test::cube(g, 100.0);
    process::Stock stock(g, root);
    std::vector<sweep::Move> moves;
    for (int j = 0; j < 2000; ++j) {
      const double y = 0.05 * j;
      const double z = 97.0 + 0.5 * ((j % 7) / 7.0);
      moves.push_back(j % 2 == 0 ? sweep::Move{{-5, y, z}, {105, y, z}}
                                 : sweep::Move{{105, y, z}, {-5, y, z}});
    }
    stock.cut(sweep::ball_end(3.0, 30.0), moves);
    out.program = stock.program().program;
    Numbers rng(0x5eed0164);
    for (int i = 0; i < 600; ++i) out.points.push_back(rng.in({0, 0, 90}, {100, 100, 101}));
    out.whole.resize(out.points.size());
    eval::make_reference_evaluator(out.program)->eval(out.points, {}, out.whole);
    return out;
  }();
  return h;
}
```
<!-- context:end -->

## Connections
- [[Heavy]] - `references` [EXTRACTED]
- [[TEST()_24]] - `calls` [EXTRACTED]
- [[budget_test.cpp]] - `contains` [EXTRACTED]
- [[program_7]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_271