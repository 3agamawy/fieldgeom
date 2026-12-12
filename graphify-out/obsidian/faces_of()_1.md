---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 390"
location: "L371"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_390
---

# faces_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:371](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:371)

```cpp
std::vector<PatchId> faces_of(const DfmReport& r) {
  std::vector<PatchId> out;
  for (const dfm::ThinWall& t : r.walls.thin) {
    add(out, t.face);
    add(out, t.opposite);
  }
  for (const dfm::Corner& c : r.corners.corners) {
    add(out, c.a);
    add(out, c.b);
  }
  for (const dfm::FaceReach& f : r.reach.faces) add(out, f.face);
  return out;
}
```
<!-- context:end -->

## Connections
- [[DfmReport]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[add()_2]] - `calls` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[vector_123]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_390