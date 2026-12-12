---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 246"
location: "L400"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# in_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:400](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:400)

```cpp
Vec3 in_box(const fg::Box3& box, std::mt19937_64& rng) {
  const Vec3 size = box.hi - box.lo;
  return 0.5 * (box.lo + box.hi) +
         Vec3{0.7 * size.x * any(rng), 0.7 * size.y * any(rng), 0.7 * size.z * any(rng)};
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[mt19937_64_9]] - `references` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246