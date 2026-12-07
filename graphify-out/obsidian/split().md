---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 6"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# split()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:72](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:72)

```cpp
// Cuts a polynomial of degree n at t: `left` is it on [0, t] and `right` on [t, 1], each in its
// own parameter from 0 to 1. With an interval for t the result holds for every t in it.
template <class T, int Size>
void split(const T* c, int n, const Interval& t, T* left, T* right) {
  T b[Size];
  std::copy(c, c + n + 1, b);
  const Interval rest = Interval(1.0) - t;
  left[0] = b[0];
  right[n] = b[n];
  for (int r = 1; r <= n; ++r) {
    for (int i = 0; i + r <= n; ++i) {
      b[i] = rest * b[i] + t * b[i + 1];
    }
    left[r] = b[0];
    right[n - r] = b[n - r];
  }
}
```
<!-- context:end -->

## Connections
- [[dot-solve()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[restricted()]] - `calls` [EXTRACTED]
- [[short_arc()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6