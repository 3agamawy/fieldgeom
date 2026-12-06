---
source_file: "src/feature/check.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L397"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# .sampled_leaf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:397](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:397)

```cpp
  const LeafTally& sampled_leaf(std::uint32_t index) {
    const auto found = tallies_.find(index);
    if (found != tallies_.end()) {
      return found->second;
    }
    return tallies_.emplace(index, sample_leaf(*program_, index, options_)).first->second;
  }
```
<!-- context:end -->

## Connections
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[Checker]] - `method` [EXTRACTED]
- [[LeafTally]] - `references` [EXTRACTED]
- [[sample_leaf()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders