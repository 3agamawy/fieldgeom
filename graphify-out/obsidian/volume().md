---
source_file: "tests/mesh_test.cpp"
type: "code"
community: "Community 46"
location: "L177"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_46
---

# volume()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[mesh_test.cpp]] · [tests/mesh_test.cpp:177](vscode://file/C:/Users/3agamawy/fieldgeom/tests/mesh_test.cpp:177)

```cpp
double volume(const Surface& s) {
  double six = 0.0;
  for (std::size_t t = 0; t < s.triangles.size() / 3; ++t) {
    const Triangle k = triangle(s, t);
    six += dot(k.a, cross(k.b, k.c));
  }
  return six / 6.0;
}
```
<!-- context:end -->

## Connections
- [[Surface_19]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[mesh_test.cpp]] - `contains` [EXTRACTED]
- [[triangle()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_46