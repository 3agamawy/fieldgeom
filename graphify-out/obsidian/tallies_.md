---
source_file: "src/feature/check.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L409"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# tallies_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:409](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:409)

```cpp
  std::map<std::uint64_t, std::vector<std::uint32_t>> leaves_;  // node -> its leaves
  std::map<std::uint32_t, LeafTally> tallies_;
```
<!-- context:end -->

## Connections
- [[Checker]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders