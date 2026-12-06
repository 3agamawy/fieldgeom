---
source_file: "tests/core_test.cpp"
type: "code"
community: "Core Unit Tests"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Unit_Tests
---

# random_vec()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[core_test.cpp]] · [tests/core_test.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/tests/core_test.cpp:31)

```cpp
Vec3 random_vec(std::mt19937_64& rng, double extent) {
  return {uniform(rng, -extent, extent), uniform(rng, -extent, extent),
          uniform(rng, -extent, extent)};
}
```
<!-- context:end -->

## Connections
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[core_test.cpp]] - `contains` [EXTRACTED]
- [[mt19937_64_4]] - `references` [EXTRACTED]
- [[uniform()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Unit_Tests