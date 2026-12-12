---
source_file: "tests/view_test.cpp"
type: "code"
community: "Community 413"
location: "L380"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_413
---

# EndCounts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_test.cpp]] · [tests/view_test.cpp:380](vscode://file/C:/Users/3agamawy/fieldgeom/tests/view_test.cpp:380)

```cpp
// Mark 142: the ends of the pieces, against the equations of a box with an optional round hole
// along z. `half` are the half sides of the box.
struct EndCounts {
  std::uint64_t witnesses = 0;
  std::uint64_t with_ends = 0;
  std::uint64_t ends = 0;
  std::uint64_t outside = 0;    // a line that is neither an edge of the face nor touches the hole
  std::uint64_t on_far = 0;     // a line on a witness farther than its footprint from every edge
  std::uint64_t missing = 0;    // no line on a witness with an edge within 0.9 footprints
  double worst_straight = 0.0;  // how far a line was from its straight edge, mm
  double worst_round = 0.0;     // ... from touching the hole, mm
};
```
<!-- context:end -->

## Connections
- [[ends_6]] - `defines` [EXTRACTED]
- [[judge_ends()]] - `references` [EXTRACTED]
- [[missing_4]] - `defines` [EXTRACTED]
- [[on_far]] - `defines` [EXTRACTED]
- [[outside_4]] - `defines` [EXTRACTED]
- [[uint64_t_58]] - `references` [EXTRACTED]
- [[view_test.cpp]] - `contains` [EXTRACTED]
- [[with_ends]] - `defines` [EXTRACTED]
- [[witnesses_2]] - `defines` [EXTRACTED]
- [[worst_round]] - `defines` [EXTRACTED]
- [[worst_straight]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_413