---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 212"
location: "L246"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# seen_from()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:246](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:246)

```cpp
// The numbers of all faces as a frame sees them. The order of the faces does not matter.
std::uint64_t seen_from(const Model& m, Counter& counter, const Frame3& frame) {
  Numbers numbers;
  std::uint64_t all = 0;
  for (const Face& face : m.faces) {
    counter.face(face, frame, numbers);
    std::uint64_t h = 1;
    for (const std::int64_t v : numbers) h = mixed(h, static_cast<std::uint64_t>(v));
    all += mixed(h, 2);
  }
  return all;
}
```
<!-- context:end -->

## Connections
- [[Counter]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Model_11]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_2]] - `calls` [EXTRACTED]
- [[mixed()]] - `calls` [INFERRED]
- [[uint64_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212