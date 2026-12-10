---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L767"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .read_loops()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:767](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:767)

```cpp
  // Reads the loops of one face. Returns why they cannot bound an exact face, or nothing.
  std::string read_loops(const Face& face, std::uint32_t index, std::vector<TrimUse>& uses) {
    std::string why = face.complete ? "" : "part of its boundary could not be read";
    const auto fails = [&why](const std::string& reason) {
      if (why.empty()) {
        why = reason;
      }
    };
    for (const Loop& loop : face.loops) {
      const std::size_t n = loop.coedges.size();
      for (std::size_t i = 0; i < n; ++i) {
        const CoEdge& ce = loop.coedges[i];
        const CoEdge& next = loop.coedges[(i + 1) % n];
        if (ce.edge >= m.edges.size() || next.edge >= m.edges.size()) {
          fails("its boundary names an edge that the model does not have");
          return why;
        }
        const Edge& e = m.edges[ce.edge];
        const std::uint32_t pe = edge(ce.edge);
        PEdge& prepared = d.edges[pe];
        if (prepared.uses < 2) {
          prepared.face[prepared.uses] = index;
        }
        prepared.uses = static_cast<std::uint8_t>(std::min(prepared.uses + 1, 255));
        if (edge_why[pe] != nullptr) {
          fails(std::string("an edge of it ") + edge_why[pe]);
        }
        uses.push_back({pe, e.same_sense != ce.reversed});
        // The loop must be a closed chain: this edge ends where the next one starts.
        const Edge& en = m.edges[next.edge];
        if ((ce.reversed ? e.v0 : e.v1) != (next.reversed ? en.v1 : en.v0)) {
          fails("its boundary is not closed");
        }
      }
    }
    return why;
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_4]] - `calls` [EXTRACTED]
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[Builder_2]] - `method` [EXTRACTED]
- [[Face_4]] - `references` [EXTRACTED]
- [[TrimUse]] - `references` [EXTRACTED]
- [[string_21]] - `references` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]
- [[vector_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151