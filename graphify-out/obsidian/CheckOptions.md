---
source_file: "include/fieldgeom/feature/check.h"
type: "code"
community: "Fixture Solid Builders"
location: "L64"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# CheckOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::CheckOptions` · in [[featurecheck.h]] · [include/fieldgeom/feature/check.h:64](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/check.h:64)

```cpp
struct CheckOptions {
  std::uint32_t samples = 20000;          // seeded points per leaf of a primitive
  std::uint32_t imported_samples = 4000;  // per imported solid, which answers more slowly
  std::uint32_t sectors = 72;             // 5 degrees each
  std::uint64_t seed = 0x5eed'2c25;
};
```
<!-- context:end -->

## Connections
- [[dot-Checker()]] - `references` [EXTRACTED]
- [[Checker]] - `references` [EXTRACTED]
- [[check()_2]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `contains` [EXTRACTED]
- [[imported_samples]] - `defines` [EXTRACTED]
- [[sample_leaf()]] - `references` [EXTRACTED]
- [[samples_3]] - `defines` [EXTRACTED]
- [[sectors_1]] - `defines` [EXTRACTED]
- [[seed]] - `defines` [EXTRACTED]
- [[uint32_t_27]] - `references` [EXTRACTED]
- [[uint64_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders