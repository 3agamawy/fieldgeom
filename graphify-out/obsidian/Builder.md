---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 145"
location: "L339"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# Builder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:339](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:339)

```cpp
struct Builder {
  const Model& m;
  FaceSet::Data& d;
  Diagnostics& diags;
  std::vector<std::uint32_t> edge_of;  // Model::edges index -> d.edges index
  std::vector<char> edge_ok;           // by d.edges index: it has a stretch
  std::vector<char> vertex_bad;        // by vertex: a face around it gives no normal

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

  void bound_only(const Face& face, const char* why) {
    diags.add(Severity::Warning, "face_set.bound_only", face.source, 0,
              "face " + ref(face.source) + " cannot be evaluated: " + why,
              "near this face no distance is given. Away from it results are unaffected");
  }

  // Adds the corners of one face to the normals of its vertices.
  void corners(const PFace& f, const Face& face, std::vector<Vec3>& sum,
               std::vector<double>& angle) {
    for (const Loop& loop : face.loops) {
      const std::size_t n = loop.coedges.size();
      for (std::size_t i = 0; i < n; ++i) {
        const CoEdge& in = loop.coedges[i];
        const CoEdge& out = loop.coedges[(i + 1) % n];
        const Edge& e_in = m.edges[in.edge];
        const std::uint32_t v = in.reversed ? e_in.v0 : e_in.v1;
        if (!f.exact) {
          vertex_bad[v] = 1;
          continue;
        }
        const PEdge& pin = d.edges[edge_of[in.edge]];
        const PEdge& pout = d.edges[edge_of[out.edge]];
        const bool along_in = e_in.same_sense != in.reversed;
```
*… 221 more lines: [src/brep/face_set_build.cpp:339-639](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:339)*
<!-- context:end -->

## Connections
- [[dot-bound_only()]] - `method` [EXTRACTED]
- [[dot-corners()]] - `method` [EXTRACTED]
- [[dot-edge()_1]] - `method` [EXTRACTED]
- [[dot-grow()]] - `method` [EXTRACTED]
- [[dot-read_loops()]] - `method` [EXTRACTED]
- [[dot-run()_2]] - `method` [EXTRACTED]
- [[Data_1]] - `references` [EXTRACTED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[F5 a cone face that holds its apex with no vertex or edge there reaches the apex]] - `rationale_for` [INFERRED]
- [[Model]] - `references` [EXTRACTED]
- [[edge_of]] - `defines` [EXTRACTED]
- [[edge_ok]] - `defines` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]
- [[vector_19]] - `references` [EXTRACTED]
- [[vertex_bad]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145