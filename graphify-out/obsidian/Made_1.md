---
source_file: "tests/recognise_test.cpp"
type: "code"
community: "Community 275"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_275
---

# Made

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise_test.cpp]] · [tests/recognise_test.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/tests/recognise_test.cpp:54)

```cpp
// What the generator made, as tools/gen_step_fixtures.py lists it (PLATE_FEATURES): the plate is
// 10 thick, its top at z = 10.
struct Made {
  const char* what;
  RoundKind kind;
  Recognition state;
  double x, y;
  double radius;     // at `from`
  double radius_to;  // at `to`
  double z_from, z_to;
  bool through;
  std::size_t faces;
};
```
<!-- context:end -->

## Connections
- [[Recognition]] - `references` [EXTRACTED]
- [[RoundKind]] - `references` [EXTRACTED]
- [[faces_12]] - `defines` [EXTRACTED]
- [[is()_1]] - `references` [EXTRACTED]
- [[kind_26]] - `defines` [EXTRACTED]
- [[radius_5]] - `defines` [EXTRACTED]
- [[radius_to_1]] - `defines` [EXTRACTED]
- [[recognise_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_41]] - `references` [EXTRACTED]
- [[state_10]] - `defines` [EXTRACTED]
- [[through_2]] - `defines` [EXTRACTED]
- [[what_2]] - `defines` [EXTRACTED]
- [[x_12]] - `defines` [EXTRACTED]
- [[y_9]] - `defines` [EXTRACTED]
- [[z_from]] - `defines` [EXTRACTED]
- [[z_to]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_275