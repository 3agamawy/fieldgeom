---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L722"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# Builder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:722](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:722)

```cpp
struct Builder {
  const Model& m;
  FaceSet::Data& d;
  Diagnostics& diags;
  std::vector<std::uint32_t> edge_of;  // Model::edges index -> d.edges index
  // By d.edges index: why the edge cannot be evaluated, as words that finish the sentence "an
  // edge of it ...". nullptr: it can.
  std::vector<const char*> edge_why;
  std::vector<char> vertex_bad;  // by vertex: a face around it gives no normal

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
```
*… 320 more lines: [src/brep/face_set_build.cpp:722-1121](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:722)*
<!-- context:end -->

## Connections
- [[dot-bound_only()]] - `method` [EXTRACTED]
- [[dot-corners()_3]] - `method` [EXTRACTED]
- [[dot-edge()_4]] - `method` [EXTRACTED]
- [[dot-freeform()_1]] - `method` [EXTRACTED]
- [[dot-hierarchies()]] - `method` [EXTRACTED]
- [[dot-inner_uses()]] - `method` [EXTRACTED]
- [[dot-read_loops()]] - `method` [EXTRACTED]
- [[dot-run()_4]] - `method` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[F5 a cone face that holds its apex with no vertex or edge there reaches the apex]] - `rationale_for` [INFERRED]
- [[Model_11]] - `references` [EXTRACTED]
- [[edge_of]] - `defines` [EXTRACTED]
- [[edge_why]] - `defines` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_20]] - `references` [EXTRACTED]
- [[vector_25]] - `references` [EXTRACTED]
- [[vertex_bad]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151