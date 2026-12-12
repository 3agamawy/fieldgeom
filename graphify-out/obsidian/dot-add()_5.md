---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# .add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:118](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:118)

```cpp
    // The sample at t, taken now if none is within `near` of it. Kept in the order of t. Two
    // samples a rounding apart would give a chord of any slope: the search below comes back to
    // the places it has been, and must find them.
    Interval add(const Stage& stage, const IVec3& q, const IVec3& m, double t, double near) {
      int i = 0;
      while (i < n && at[i].t < t) ++i;
      if (i < n && at[i].t - t <= near) return at[i].g;
      if (i > 0 && t - at[i - 1].t <= near) return at[i - 1].g;
      const Interval g = along_move(stage, q, m, Interval(t));
      if (n == kMost) return g;
      for (int k = n; k > i; --k) at[k] = at[k - 1];
      at[i] = {t, g};
      ++n;
      return g;
    }
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Samples]] - `method` [EXTRACTED]
- [[Stage]] - `references` [EXTRACTED]
- [[along_move()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4