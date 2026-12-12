---
source_file: "tests/surface_golden_test.cpp"
type: "code"
community: "Community 57"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# put_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_golden_test.cpp]] · [tests/surface_golden_test.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/tests/surface_golden_test.cpp:42)

```cpp
// What a face was called before step #1, and is still called through the record's accessors.
void put_face(Hasher& h, const fg::eval::PatchId& p) {
  h.put(static_cast<std::uint64_t>(p.node()));
  h.put(static_cast<std::uint32_t>(p.face()));
  h.put(static_cast<std::uint32_t>(p.instance()));
}
```
<!-- context:end -->

## Connections
- [[dot-face()_5]] - `calls` [INFERRED]
- [[dot-instance()]] - `calls` [INFERRED]
- [[dot-node()_1]] - `calls` [INFERRED]
- [[Hasher]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[surface_golden_test.cpp]] - `contains` [EXTRACTED]
- [[surface_hash()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_57