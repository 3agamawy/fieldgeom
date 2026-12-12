---
source_file: "src/feature/check.cpp"
type: "code"
community: "Community 334"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_334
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
- [[bound_only_4]] - `defines` [EXTRACTED]
- [[covered_1]] - `defines` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[has_1]] - `defines` [EXTRACTED]
- [[samples_4]] - `defines` [EXTRACTED]
- [[shown_4]] - `defines` [EXTRACTED]
- [[shows_1]] - `defines` [EXTRACTED]
- [[uint32_t_72]] - `references` [EXTRACTED]
- [[uint8_t_15]] - `references` [EXTRACTED]
- [[unknown_6]] - `defines` [EXTRACTED]
- [[vector_102]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_334