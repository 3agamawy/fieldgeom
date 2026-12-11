---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 154"
location: "L21"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# seams_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:21](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:21)

```cpp
// Edges that one face uses twice. Where such a seam lies says nothing about the shape.
std::vector<char> seams_of(const Model& m) {
  std::vector<char> seam(m.edges.size(), 0);
  std::vector<std::size_t> last(m.edges.size(), 0);
  for (std::size_t i = 0; i < m.faces.size(); ++i) {
    for (const Loop& l : m.faces[i].loops) {
      for (const CoEdge& c : l.coedges) {
        if (c.edge >= m.edges.size()) continue;
        seam[c.edge] = last[c.edge] == i + 1 ? 1 : seam[c.edge];
        last[c.edge] = i + 1;
      }
    }
  }
  return seam;
}
```
<!-- context:end -->

## Connections
- [[Model_10]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[vector_94]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154