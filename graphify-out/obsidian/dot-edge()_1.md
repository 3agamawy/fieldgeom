---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 154"
location: "L348"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# .edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:348](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:348)

```cpp
  // The prepared edge for a model edge, made on first use.
  std::uint32_t edge(std::uint32_t model_edge) {
    if (edge_of[model_edge] != kNoIndex) {
      return edge_of[model_edge];
    }
    const Edge& e = m.edges[model_edge];
    PEdge pe;
    const bool ok = make_stretch(m, e, pe.st);
    if (ok) {
      pe.v0 = e.same_sense ? e.v0 : e.v1;
      pe.v1 = e.same_sense ? e.v1 : e.v0;
    }
    d.edges.push_back(pe);
    edge_ok.push_back(ok ? 1 : 0);
    edge_of[model_edge] = static_cast<std::uint32_t>(d.edges.size() - 1);
    return edge_of[model_edge];
  }
```
<!-- context:end -->

## Connections
- [[dot-read_loops()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[make_stretch()_1]] - `calls` [EXTRACTED]
- [[uint32_t_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154