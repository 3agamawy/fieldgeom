---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 30"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_30
---

# Numbers

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::Numbers` · in [[cut_support.h]] · [tests/cut_support.h:18](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h:18)

```cpp
// SplitMix64: the same numbers from every standard library.
struct Numbers {
  std::uint64_t state;
  explicit Numbers(std::uint64_t seed) : state(seed) {}
  std::uint64_t next() {
    std::uint64_t z = (state += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
  }
  double between(double lo, double hi) {
    return lo + (hi - lo) * (static_cast<double>(next() >> 11) * 0x1.0p-53);
  }
  Vec3 in(const Vec3& lo, const Vec3& hi) {
    const double x = between(lo.x, hi.x);
    const double y = between(lo.y, hi.y);
    return {x, y, between(lo.z, hi.z)};
  }
};
```
<!-- context:end -->

## Connections
- [[dot-Numbers()]] - `method` [EXTRACTED]
- [[dot-between()_1]] - `method` [EXTRACTED]
- [[dot-in()]] - `method` [EXTRACTED]
- [[dot-next()_1]] - `method` [EXTRACTED]
- [[cut_support.h]] - `contains` [EXTRACTED]
- [[state_12]] - `defines` [EXTRACTED]
- [[uint64_t_39]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_30