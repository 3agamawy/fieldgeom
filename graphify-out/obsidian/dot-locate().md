---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 178"
location: "L191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# .locate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:191](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:191)

```cpp
  // The root of a polynomial that rises or falls all the way, found on the middles of its
  // coefficients. Newton's steps, and halving whenever a step leaves the part known to hold it.
  static double locate(const double* c, int n, bool rising) {
    double lo = 0.0;
    double hi = 1.0;
    double x = 0.5;
    if ((c[0] < 0.0) != (c[n] < 0.0) && c[0] != c[n]) {
      x = std::clamp(c[0] / (c[0] - c[n]), 0.0, 1.0);
    }
    double b[kMaxPoly + 1];
    for (int round = 0; round < 80; ++round) {
      std::copy(c, c + n + 1, b);
      for (int r = 1; r < n; ++r) {
        for (int i = 0; i + r <= n; ++i) {
          b[i] = (1.0 - x) * b[i] + x * b[i + 1];
        }
      }
      const double v = (1.0 - x) * b[0] + x * b[1];
      const double slope = n * (b[1] - b[0]);
      if (v == 0.0) {
        return x;
      }
      ((v < 0.0) == rising ? lo : hi) = x;
      double next = slope != 0.0 ? x - v / slope : 0.5 * (lo + hi);
      if (!(next > lo && next < hi)) {
        next = 0.5 * (lo + hi);
      }
      if (std::fabs(next - x) <= 0x1p-52 || hi - lo <= 0x1p-52) {
        return next;
      }
      x = next;
    }
    return x;
  }
```
<!-- context:end -->

## Connections
- [[dot-one_root()]] - `calls` [EXTRACTED]
- [[Isolator]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178