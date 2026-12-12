---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 343"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_343
---

# Wall

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:72](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:72)

```cpp
struct Wall {
  Round round;
  bool material = false;
  bool exact = true;
  std::vector<std::uint32_t> faces;
  std::vector<Rim> rims;            // by w
  std::uint32_t other_borders = 0;  // border edges that are not circles about the axis
  double lo = 0.0;                  // the reach of its vertices along the axis
  double hi = 0.0;
  bool has_reach = false;
  double covered = 0.0;      // 0 to 1: the least of three heights
  double covered_mid = 0.0;  // at the middle height
  bool whole = false;
  bool to_apex = false;  // a cone with one rim that runs to its apex
  RoundEnd end_lo = RoundEnd::Other;
  RoundEnd end_hi = RoundEnd::Other;
  std::uint32_t joined_lo = kNoFeature;  // the wall at that end, when it is one
  std::uint32_t joined_hi = kNoFeature;
};
```
<!-- context:end -->

## Connections
- [[Reader_1]] - `references` [EXTRACTED]
- [[Rim]] - `references` [EXTRACTED]
- [[Round]] - `references` [EXTRACTED]
- [[RoundEnd]] - `references` [EXTRACTED]
- [[covered_2]] - `defines` [EXTRACTED]
- [[covered_mid]] - `defines` [EXTRACTED]
- [[end_hi]] - `defines` [EXTRACTED]
- [[end_lo]] - `defines` [EXTRACTED]
- [[exact_9]] - `defines` [EXTRACTED]
- [[faces_15]] - `defines` [EXTRACTED]
- [[has_reach]] - `defines` [EXTRACTED]
- [[hi_21]] - `defines` [EXTRACTED]
- [[joined_hi]] - `defines` [EXTRACTED]
- [[joined_lo]] - `defines` [EXTRACTED]
- [[lo_22]] - `defines` [EXTRACTED]
- [[material_1]] - `defines` [EXTRACTED]
- [[other_borders]] - `defines` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[rims]] - `defines` [EXTRACTED]
- [[round_6]] - `defines` [EXTRACTED]
- [[to_apex]] - `defines` [EXTRACTED]
- [[uint32_t_44]] - `references` [EXTRACTED]
- [[vector_74]] - `references` [EXTRACTED]
- [[whole_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_343