---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L190"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# settle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:190](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:190)

```cpp
// The point of both surfaces that lies in the plane through `from` across `t`.
bool settle(const Carrier& a, const Carrier& b, const Vec3& from, const Vec3& t, Vec3& p) {
  p = from;
  for (int i = 0; i < 20; ++i) {
    const double fa = value(a, p);
    const double fb = value(b, p);
    Vec3 step;
    if (!solve(normal(a, p), normal(b, p), t, {-fa, -fb, dot(t, from - p)}, step)) return false;
    p = p + step;
    if (norm(step) < 1e-13 * (1.0 + norm(p))) return true;
  }
  return std::fabs(value(a, p)) < 1e-11 && std::fabs(value(b, p)) < 1e-11;
}
```
<!-- context:end -->

## Connections
- [[Carrier]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[normal()]] - `calls` [EXTRACTED]
- [[solve()]] - `calls` [EXTRACTED]
- [[value()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20