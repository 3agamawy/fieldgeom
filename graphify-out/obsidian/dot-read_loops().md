---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 145"
location: "L366"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# .read_loops()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:366](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:366)

```cpp
  // Reads the loops of one face. False when they cannot bound an exact face.
  bool read_loops(const Face& face, std::uint32_t index, std::vector<TrimUse>& uses) {
    bool ok = face.complete;
    for (const Loop& loop : face.loops) {
      const std::size_t n = loop.coedges.size();
      for (std::size_t i = 0; i < n; ++i) {
        const CoEdge& ce = loop.coedges[i];
        if (ce.edge >= m.edges.size()) {
          return false;
        }
        const Edge& e = m.edges[ce.edge];
        const std::uint32_t pe = edge(ce.edge);
        PEdge& prepared = d.edges[pe];
        if (prepared.uses < 2) {
          prepared.face[prepared.uses] = index;
        }
        ++prepared.uses;
        ok = ok && edge_ok[pe] != 0;
        uses.push_back({pe, e.same_sense != ce.reversed});
        // The loop must be a closed chain: this edge ends where the next one starts.
        const CoEdge& next = loop.coedges[(i + 1) % n];
        if (next.edge >= m.edges.size()) {
          return false;
        }
        const Edge& en = m.edges[next.edge];
        ok = ok && (ce.reversed ? e.v0 : e.v1) == (next.reversed ? en.v1 : en.v0);
      }
    }
    return ok;
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_1]] - `calls` [EXTRACTED]
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[Face]] - `references` [EXTRACTED]
- [[TrimUse]] - `references` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]
- [[vector_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145