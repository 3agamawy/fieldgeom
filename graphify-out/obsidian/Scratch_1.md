---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# Scratch

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:47)

```cpp
// Working memory of one thread, reused from query to query.
struct Scratch {
  std::vector<Nearest> near;
  std::vector<std::uint32_t> near_stamp;
  std::vector<std::uint32_t> sign_stamp;
  std::uint32_t stamp = 0;
  std::vector<Hit> hits;
  std::vector<std::uint32_t> uses;
  std::vector<std::uint32_t> stack;
  std::vector<std::uint32_t> edge_stack;
  std::vector<std::uint32_t> met;  // the faces a ray may meet
  std::vector<Interval> ray;
  std::vector<PatchCrossing> through;
};
```
<!-- context:end -->

## Connections
- [[Hit]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Nearest_4]] - `references` [EXTRACTED]
- [[PatchCrossing]] - `references` [EXTRACTED]
- [[boundary_at()]] - `references` [EXTRACTED]
- [[by_rays()]] - `references` [EXTRACTED]
- [[edge_stack]] - `defines` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[finish_hit()]] - `references` [EXTRACTED]
- [[follow_ray()]] - `references` [EXTRACTED]
- [[hit_face()]] - `references` [EXTRACTED]
- [[hits]] - `defines` [EXTRACTED]
- [[met]] - `defines` [EXTRACTED]
- [[near_6]] - `defines` [EXTRACTED]
- [[near_stamp]] - `defines` [EXTRACTED]
- [[ray_1]] - `defines` [EXTRACTED]
- [[scratch_for()]] - `references` [EXTRACTED]
- [[sign_stamp]] - `defines` [EXTRACTED]
- [[stack]] - `defines` [EXTRACTED]
- [[stamp]] - `defines` [EXTRACTED]
- [[through]] - `defines` [EXTRACTED]
- [[try_edges()]] - `references` [EXTRACTED]
- [[uint32_t_24]] - `references` [EXTRACTED]
- [[uses_2]] - `defines` [EXTRACTED]
- [[vector_43]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17