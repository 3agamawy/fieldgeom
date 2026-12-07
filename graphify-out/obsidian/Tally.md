---
source_file: "src/feature/check.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# Tally

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:61](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:61)

```cpp
// What the samples on one face of one leaf found.
struct Tally {
  std::uint32_t samples = 0;
  std::uint32_t shown = 0;
  std::uint32_t covered = 0;
  std::uint32_t unknown = 0;
  std::uint32_t bound_only = 0;
  std::vector<std::uint8_t> has;    // per sector: a sample fell there
  std::vector<std::uint8_t> shows;  // per sector: one of them shows
};
```
<!-- context:end -->

## Connections
- [[LeafTally]] - `references` [EXTRACTED]
- [[bound_only_2]] - `defines` [EXTRACTED]
- [[covered_1]] - `defines` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[has]] - `defines` [EXTRACTED]
- [[samples_5]] - `defines` [EXTRACTED]
- [[shown_1]] - `defines` [EXTRACTED]
- [[shows]] - `defines` [EXTRACTED]
- [[uint32_t_23]] - `references` [EXTRACTED]
- [[uint8_t_4]] - `references` [EXTRACTED]
- [[unknown_4]] - `defines` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders