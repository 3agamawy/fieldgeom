---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L945"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:945](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:945)

```cpp
  void run(std::uint32_t solid_index) {
    if (solid_index >= m.solids.size()) {
      d.info.bounds = Box3::everything();
      d.info.unbounded = 1;
      diags.add(Severity::Error, "face_set.unbounded", SourceRef{}, 0,
                "the model has no solid number " + std::to_string(solid_index),
                "nothing can be evaluated");
      return;
    }
    const Solid& solid = m.solids[solid_index];
    edge_of.assign(m.edges.size(), kNoIndex);
    vertex_bad.assign(m.vertices.size(), 0);
    d.of_model.assign(m.faces.size(), kNoIndex);
    d.vertices.resize(m.vertices.size());
    for (std::size_t i = 0; i < m.vertices.size(); ++i) {
      d.vertices[i].point = m.vertices[i].point;
    }
    d.info.closed = !solid.shells.empty();
    std::vector<std::vector<TrimUse>> uses;
    std::vector<std::string> loops_why;
    for (const Shell& shell : solid.shells) {
      d.info.closed = d.info.closed && shell.closed;
      for (const std::uint32_t fi : shell.faces) {
        if (fi >= m.faces.size() || d.of_model[fi] != kNoIndex) {
          continue;
        }
        const Face& face = m.faces[fi];
        PFace f;
        f.model_face = fi;
        f.sense = face.same_sense ? 1.0 : -1.0;
        const auto index = static_cast<std::uint32_t>(d.faces.size());
        d.of_model[fi] = index;
        uses.emplace_back();
        loops_why.push_back(read_loops(face, index, uses.back()));
        d.faces.push_back(f);
      }
    }
    for (PEdge& e : d.edges) {
      e.seam = e.uses == 2 && e.face[0] == e.face[1];
    }
    d.info.faces = static_cast<std::uint32_t>(d.faces.size());
    d.info.model_faces = static_cast<std::uint32_t>(m.faces.size());

    // What is exact, and a box for every face.
    const double pad0 = d.info.tolerance;
    bool any_box = false;
    std::vector<char> is_cone(d.faces.size(), 0);
    for (std::uint32_t index = 0; index < d.faces.size(); ++index) {
      PFace& f = d.faces[index];
      const Face& face = m.faces[f.model_face];
      const bool geom = face.surface < m.surfaces.size() && prepare(m.surfaces[face.surface], f.g);
      std::string why;
      if (!loops_why[index].empty()) {
        why = loops_why[index];
      } else {
        const std::vector<char> inner = inner_uses(uses[index]);
        for (std::size_t i = 0; i < inner.size(); ++i) {
          if (inner[i] == 0) {
            f.trim.push_back(uses[index][i]);
          }
        }
        if (!geom) {
          why = freeform(face, inner, f);
        } else if (f.g.kind == SurfaceKind::Sphere) {
          if (!f.trim.empty() && !prepare_sphere(d, f)) {
            why = "no point of its sphere could be placed inside or outside its boundary";
          }
        } else if (f.g.kind == SurfaceKind::Torus) {
          if (!f.trim.empty() && !prepare_torus(d, f) && !prepare_torus_rings(d, f)) {
            why = "no point of its torus could be placed inside or outside its boundary";
          }
        } else if (f.trim.empty()) {
          why = "it has no boundary, so it has no end";
        }
      }
      f.exact = why.empty();
      if (!f.exact) {
        f.trim.clear();
        f.known.clear();
      }
```
*… 106 more lines: [src/brep/face_set_build.cpp:945-1130](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:945)*
<!-- context:end -->

## Connections
- [[dot-bound_only()]] - `calls` [EXTRACTED]
- [[dot-corners()_3]] - `calls` [EXTRACTED]
- [[dot-everything()]] - `calls` [EXTRACTED]
- [[dot-freeform()_1]] - `calls` [EXTRACTED]
- [[dot-hierarchies()]] - `calls` [EXTRACTED]
- [[dot-in_trim()]] - `calls` [INFERRED]
- [[dot-inner_uses()]] - `calls` [EXTRACTED]
- [[dot-prepare()]] - `calls` [INFERRED]
- [[dot-read_loops()]] - `calls` [EXTRACTED]
- [[Builder_2]] - `method` [EXTRACTED]
- [[apex_side()]] - `calls` [EXTRACTED]
- [[face_box()]] - `calls` [EXTRACTED]
- [[grown()]] - `calls` [EXTRACTED]
- [[hull()]] - `calls` [INFERRED]
- [[inflate()]] - `calls` [INFERRED]
- [[prepare_sphere()]] - `calls` [EXTRACTED]
- [[prepare_torus()]] - `calls` [EXTRACTED]
- [[prepare_torus_rings()]] - `calls` [EXTRACTED]
- [[ref()_1]] - `calls` [EXTRACTED]
- [[uint32_t_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151