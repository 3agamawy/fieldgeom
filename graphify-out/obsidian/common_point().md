---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L719"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# common_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:719](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:719)

```cpp
bool common_point(const Carrier& a, const Carrier& b, const Carrier& c, Vec3& p) {
  Vec3 q = p;
  for (int i = 0; i < 20; ++i) {
    Vec3 step;
    if (!solve(normal(a, q), normal(b, q), normal(c, q), {-value(a, q), -value(b, q), -value(c, q)},
               step)) {
      return false;
    }
    q = q + step;
    if (norm(q - p) > 1e-2) return false;
    if (norm(step) < 1e-13 * (1.0 + norm(q))) {
      p = q;
      return true;
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[dot-stretches()]] - `calls` [INFERRED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[normal()]] - `calls` [EXTRACTED]
- [[solve()]] - `calls` [EXTRACTED]
- [[value()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20