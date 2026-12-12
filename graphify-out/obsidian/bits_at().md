---
source_file: "tests/edit_test.cpp"
type: "code"
community: "Community 173"
location: "L230"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# bits_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[edit_test.cpp]] · [tests/edit_test.cpp:230](vscode://file/C:/Users/3agamawy/fieldgeom/tests/edit_test.cpp:230)

```cpp
std::uint64_t bits_at(const fg::api::Scene& scene, const Vec3& p) {
  return fg::eval::evaluate(*scene.program, p).sample.patch.bits;
}
```
<!-- context:end -->

## Connections
- [[Scene_13]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[edit_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173