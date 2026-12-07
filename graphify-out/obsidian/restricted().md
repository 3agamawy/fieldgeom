---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# restricted()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:102](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:102)

```cpp
// The control points of the part between t0 and t1 of a piece of degree n <= kTop.
template <class T>
void restricted(const T* c, int n, double t0, double t1, T* out) {
  T part[kTop + 1];
  T rest[kTop + 1];
  if (t1 < 1.0) {
    split<T, kTop + 1>(c, n, Interval(t1), part, rest);
  } else {
    std::copy(c, c + n + 1, part);
  }
  if (t0 > 0.0) {
    // Where t0 is in the part's own parameter: an interval that contains the exact quotient.
    split<T, kTop + 1>(part, n, Interval(t0) / Interval(t1), rest, out);
  } else {
    std::copy(part, part + n + 1, out);
  }
}
```
<!-- context:end -->

## Connections
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[point_at()_2]] - `calls` [EXTRACTED]
- [[short_arc()]] - `calls` [EXTRACTED]
- [[split()]] - `calls` [EXTRACTED]
- [[way_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6