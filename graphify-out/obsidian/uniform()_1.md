---
source_file: "tests/core_test.cpp"
type: "code"
community: "fg Tool Build"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/fg_Tool_Build
---

# uniform()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[core_test.cpp]] · [tests/core_test.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:22)

```cpp
double uniform(std::mt19937_64& rng, double lo, double hi) {
  // 53 random bits: the same sequence on every compiler, unlike the standard distributions.
  const double u = static_cast<double>(rng() >> 11) * (1.0 / 9007199254740992.0);
  return lo + (hi - lo) * u;
}
```
<!-- context:end -->

## Connections
- [[core_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64]] - `references` [EXTRACTED]
- [[random_vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/fg_Tool_Build