---
source_file: "tests/bezier_test.cpp"
type: "code"
community: "Community 236"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_236
---

# random_direction()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier_test.cpp]] · [tests/bezier_test.cpp:85](vscode://file/C:/Users/3agamawy/fieldgeom/tests/bezier_test.cpp:85)

```cpp
Vec3 random_direction(std::mt19937_64& rng) {
  for (;;) {
    const Vec3 v = random_point(rng, 1.0);
    const double len = norm(v);
    if (len > 0.1 && len <= 1.0) {
      return v / len;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bezier_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[query_point()]] - `calls` [EXTRACTED]
- [[random_frame()_1]] - `calls` [EXTRACTED]
- [[random_point()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_236