---
source_file: "include/fieldgeom/feature/recognise.h"
type: "code"
community: "Community 258"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_258
---

# RoundFeature

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::feature::RoundFeature` · in [[recognise.h]] · [include/fieldgeom/feature/recognise.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/feature/recognise.h:72)

```cpp
struct RoundFeature {
  RoundKind kind = RoundKind::RoundWall;
  Recognition state = Recognition::Unsupported;
  std::string reason;     // empty when recognized
  bool material = false;  // true: the material is inside the wall (a boss). false: a void
  // The wall runs from `from` to `to`, both on its axis, with radius `radius` at `from` and
  // `radius_to` at `to`. For a hole with one open end, `to` is the open end. For a cone, `from`
  // is the narrow end.
  Vec3 from;
  Vec3 to;
  double radius = 0.0;
  double radius_to = 0.0;
  RoundEnd end_from = RoundEnd::Other;
  RoundEnd end_to = RoundEnd::Other;
  bool through = false;                   // a hole: open at both ends
  double round = 0.0;                     // how much of the way round the wall goes, 0 to 1
  std::vector<std::uint32_t> faces;       // the wall: indices into Model::faces, increasing
  std::vector<std::uint32_t> faces_from;  // the faces on the other side of the rim at `from`
  std::vector<std::uint32_t> faces_to;
  std::uint32_t of = kNoFeature;  // a countersink or a seat: the entry of its hole in the list
  friend bool operator==(const RoundFeature&, const RoundFeature&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-name()_1]] - `references` [EXTRACTED]
- [[dot-side()_1]] - `references` [EXTRACTED]
- [[EditedRound]] - `references` [EXTRACTED]
- [[Recognition]] - `references` [EXTRACTED]
- [[RoundEnd]] - `references` [EXTRACTED]
- [[RoundEntry]] - `references` [EXTRACTED]
- [[RoundFeatures]] - `references` [EXTRACTED]
- [[RoundKind]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[end_from]] - `defines` [EXTRACTED]
- [[end_to]] - `defines` [EXTRACTED]
- [[faces_10]] - `defines` [EXTRACTED]
- [[faces_from]] - `defines` [EXTRACTED]
- [[faces_to]] - `defines` [EXTRACTED]
- [[find_edit()]] - `references` [EXTRACTED]
- [[from_7]] - `defines` [EXTRACTED]
- [[is()_1]] - `references` [EXTRACTED]
- [[kind_21]] - `defines` [EXTRACTED]
- [[material]] - `defines` [EXTRACTED]
- [[of]] - `defines` [EXTRACTED]
- [[radius_3]] - `defines` [EXTRACTED]
- [[radius_to]] - `defines` [EXTRACTED]
- [[reason_2]] - `defines` [EXTRACTED]
- [[recognise.h]] - `contains` [EXTRACTED]
- [[round_4]] - `defines` [EXTRACTED]
- [[state_9]] - `defines` [EXTRACTED]
- [[string_71]] - `references` [EXTRACTED]
- [[through_1]] - `defines` [EXTRACTED]
- [[to_4]] - `defines` [EXTRACTED]
- [[uint32_t_54]] - `references` [EXTRACTED]
- [[vector_79]] - `references` [EXTRACTED]
- [[what_of()]] - `references` [EXTRACTED]
- [[write_json()_1]] - `references` [EXTRACTED]
- [[write_members()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_258