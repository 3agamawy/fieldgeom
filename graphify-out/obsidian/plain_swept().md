---
source_file: "tests/stock_test.cpp"
type: "code"
community: "Community 170"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# plain_swept()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock_test.cpp]] · [tests/stock_test.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stock_test.cpp:43)

```cpp
// The distance from p to what the two tools swept, without the engine.
double plain_swept(const Scene& s, const Vec3& p) {
  double least = 1e300;
  for (const sweep::Move& mv : s.first) {
    least = std::min(least, test::plain_swept(4.0, 1.0, 30.0, mv, p));
  }
  for (const sweep::Move& mv : s.second) {
    least = std::min(least, test::plain_swept(3.0, 3.0, 30.0, mv, p));
  }
  return least;
}
```
<!-- context:end -->

## Connections
- [[Scene_2]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[plain_swept()]] - `calls` [EXTRACTED]
- [[stock_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170