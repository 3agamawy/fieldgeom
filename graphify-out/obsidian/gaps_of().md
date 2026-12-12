---
source_file: "tests/far_from_origin_test.cpp"
type: "code"
community: "Community 67"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# gaps_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[far_from_origin_test.cpp]] · [tests/far_from_origin_test.cpp:118](vscode://file/C:/Users/3agamawy/fieldgeom/tests/far_from_origin_test.cpp:118)

```cpp
double gaps_of(const fg::api::Scene& scene) {
  double gaps = 0.0;
  for (const auto& program : {scene.program, scene.field()}) {
    for (const auto& set : program->face_sets) gaps = std::max(gaps, 2.0 * set->info().tolerance);
  }
  return gaps;
}
```
<!-- context:end -->

## Connections
- [[dot-field()_2]] - `calls` [INFERRED]
- [[Scene_37]] - `references` [EXTRACTED]
- [[compare()_3]] - `calls` [EXTRACTED]
- [[far_from_origin_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67