---
source_file: "tests/shell_test.cpp"
type: "code"
community: "Community 177"
location: "L217"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_177
---

# touching()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shell_test.cpp]] · [tests/shell_test.cpp:217](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shell_test.cpp:217)

```cpp
std::vector<Touching> touching() {
  std::vector<Touching> out;
  // Two square bars, corner to corner: four flat faces around the edge.
  out.push_back(
      {"two square bars",
       {{{0, 0, 0}, {8, 0, 0}, {8, 6, 0}, {0, 6, 0}, {15, 6, 0}, {15, 13, 0}, {8, 13, 0}},
        {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {2, 4}, {4, 5}, {5, 6}, {6, 2}},
        {{{0, 1, 2, 3}}, {{4, 5, 6, 7}}},
        [](double x, double y) { return in_box(x, y, 0, 0, 8, 6) || in_box(x, y, 8, 6, 15, 13); }},
       {8, 6, 0}});
  // A round bar on a slab. The slab's side is cut in two there, and the bar has its seam there.
  out.push_back(
      {"a round bar on a slab",
       {{{0, 0, 0}, {20, 0, 0}, {20, 5, 0}, {9, 5, 0}, {0, 5, 0}},
        {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {3, 3, 4.0, {9, 9, 0}, true}},
        {{{0, 1, 2, 3, 4}}, {{5}}},
        [](double x, double y) { return in_box(x, y, 0, 0, 20, 5) || in_disc(x, y, 9, 9, 4); }},
       {9, 5, 0}});
  // A slab with a hole that just reaches its side: no wall is left along a line.
  out.push_back(
      {"a hole that touches the side",
       {{{0, 0, 0}, {20, 0, 0}, {20, 12, 0}, {9, 12, 0}, {0, 12, 0}},
        {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 0}, {3, 3, 4.0, {9, 8, 0}, false}},
        {{{0, 1, 2, 3, 4}, {5}}},
        [](double x, double y) { return in_box(x, y, 0, 0, 20, 12) && !in_disc(x, y, 9, 8, 4); }},
       {9, 12, 0}});
  // Two round bars side by side, each with its seam where they touch: two faces, each twice.
  out.push_back(
      {"two round bars",
       {{{0, 0, 0}},
        {{0, 0, 5.0, {-5, 0, 0}, true}, {0, 0, 3.0, {3, 0, 0}, true}},
        {{{0}}, {{1}}},
        [](double x, double y) { return in_disc(x, y, -5, 0, 5) || in_disc(x, y, 3, 0, 3); }},
       {0, 0, 0}});
  // Two round bars, each in two halves that meet where they touch: four different round faces.
  out.push_back(
      {"two round bars in halves",
       {{{0, 0, 0}, {-10, 0, 0}, {6, 0, 0}},
        {{0, 1, 5.0, {-5, 0, 0}, true},
         {1, 0, 5.0, {-5, 0, 0}, true},
         {0, 2, 3.0, {3, 0, 0}, true},
         {2, 0, 3.0, {3, 0, 0}, true}},
        {{{0, 1}}, {{2, 3}}},
        [](double x, double y) { return in_disc(x, y, -5, 0, 5) || in_disc(x, y, 3, 0, 3); }},
       {0, 0, 0}});
  return out;
}
```
<!-- context:end -->

## Connections
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[Touching]] - `references` [EXTRACTED]
- [[in_box()]] - `calls` [EXTRACTED]
- [[in_disc()]] - `calls` [EXTRACTED]
- [[shell_test.cpp]] - `contains` [EXTRACTED]
- [[vector_44]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_177