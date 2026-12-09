---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 140"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_140
---

# .part()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::part` · in [[freeform_trial.cpp]] · [bench/freeform_trial.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:38)

```cpp
  static trial::Part part(const std::vector<const PatchFace*>& faces, const Vec3& centre) {
    trial::Part out;
    out.centre[0] = centre.x;
    out.centre[1] = centre.y;
    out.centre[2] = centre.z;
    std::vector<Box> boxes;
    for (const PatchFace* f : faces) {
      add(*f, centre, out, boxes);
    }
    std::vector<std::uint32_t> order(out.pieces.size());
    std::iota(order.begin(), order.end(), 0U);
    if (!order.empty()) {
      grow(out, boxes, order);
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_12]] - `calls` [EXTRACTED]
- [[dot-grow()_3]] - `calls` [EXTRACTED]
- [[Part_10]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[vector_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_140