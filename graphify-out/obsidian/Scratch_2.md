---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Scratch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:43)

```cpp
// Working memory of one thread, reused from query to query.
struct Scratch {
  std::vector<Nearest> near;
  std::vector<std::uint32_t> near_stamp;
  std::vector<std::uint32_t> sign_stamp;
  std::uint32_t stamp = 0;
  std::vector<Hit> hits;
  std::vector<std::uint32_t> stack;
  std::vector<Interval> ray;
};
```
<!-- context:end -->

## Connections
- [[Hit]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Nearest_2]] - `references` [EXTRACTED]
- [[by_rays()]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[hit_face()]] - `references` [EXTRACTED]
- [[hits]] - `defines` [EXTRACTED]
- [[near]] - `defines` [EXTRACTED]
- [[near_stamp]] - `defines` [EXTRACTED]
- [[ray]] - `defines` [EXTRACTED]
- [[scratch_for()]] - `references` [EXTRACTED]
- [[sign_stamp]] - `defines` [EXTRACTED]
- [[stack]] - `defines` [EXTRACTED]
- [[stamp]] - `defines` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]
- [[vector_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity