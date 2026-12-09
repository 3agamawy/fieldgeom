---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L583"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:583](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:583)

```cpp
  // The prepared edge for a model edge, made on first use.
  std::uint32_t edge(std::uint32_t model_edge) {
    if (edge_of[model_edge] != kNoIndex) {
      return edge_of[model_edge];
    }
    const Edge& e = m.edges[model_edge];
    PEdge pe;
    const char* why = nullptr;
    if (e.curve >= m.curves.size()) {
      why = "has no curve";
    } else if (e.v0 >= m.vertices.size() || e.v1 >= m.vertices.size()) {
      why = "lacks a vertex";
    } else if (is_exact(m.curves[e.curve].kind)) {
      if (!make_stretch(m, e, pe.st)) {
        why = "has no length on its curve, or the curve's numbers describe none";
      }
    } else {
      PieceCurve curve;
      why = pieces_of(m, e, curve);
      if (why == nullptr) {
        pe.pieces = static_cast<std::uint32_t>(d.curves.size());
        d.curves.push_back(std::move(curve));
      }
    }
    if (why == nullptr) {
      pe.v0 = e.same_sense ? e.v0 : e.v1;
      pe.v1 = e.same_sense ? e.v1 : e.v0;
    }
    d.edges.push_back(pe);
    edge_why.push_back(why);
    edge_of[model_edge] = static_cast<std::uint32_t>(d.edges.size() - 1);
    return edge_of[model_edge];
  }
```
<!-- context:end -->

## Connections
- [[dot-read_loops()]] - `calls` [EXTRACTED]
- [[Builder_2]] - `method` [EXTRACTED]
- [[is_exact()_1]] - `calls` [INFERRED]
- [[make_stretch()]] - `calls` [EXTRACTED]
- [[pieces_of()]] - `calls` [INFERRED]
- [[uint32_t_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151