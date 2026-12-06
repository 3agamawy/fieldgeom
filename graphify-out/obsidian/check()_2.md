---
source_file: "src/brep/check.cpp"
type: "code"
community: "Web Stack Licences"
location: "L310"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:310](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:310)

```cpp
ModelCheck check(Model& model, double stated_tolerance, Diagnostics& diags) {
  ModelCheck out;
  for (const Vertex& v : model.vertices) {
    if (!out.has_extent) {
      out.extent_min = out.extent_max = v.point;
      out.has_extent = true;
      continue;
    }
    out.extent_min = {std::min(out.extent_min.x, v.point.x), std::min(out.extent_min.y, v.point.y),
                      std::min(out.extent_min.z, v.point.z)};
    out.extent_max = {std::max(out.extent_max.x, v.point.x), std::max(out.extent_max.y, v.point.y),
                      std::max(out.extent_max.z, v.point.z)};
  }
  const Vec3 size = out.has_extent ? out.extent_max - out.extent_min : Vec3{};
  const double area_noise = 1e-12 * (dot(size, size) + 1.0);

  Scratch scratch;
  scratch.uses.assign(model.edges.size(), 0);
  scratch.forward.assign(model.edges.size(), 0);
  scratch.first_face.assign(model.edges.size(), 0);
  scratch.vertex_seen.assign(model.vertices.size(), 0);
  std::vector<std::uint32_t> edge_stamp(model.edges.size(), 0);
  std::uint32_t stamp = 0;

  for (Solid& solid : model.solids) {
    SolidCheck sc;
    ++stamp;
    for (Shell& shell : solid.shells) {
      sc.shells.push_back(check_shell(model, shell, scratch, diags));
      for (std::uint32_t fi : shell.faces) {
        if (fi >= model.faces.size()) continue;
        const Face& face = model.faces[fi];
        const bool has_surface = face.surface < model.surfaces.size();
        const SurfaceKind kind =
            has_surface ? model.surfaces[face.surface].kind : SurfaceKind::Unsupported;
        ++sc.faces_by_kind[static_cast<int>(kind)];
        const bool exact_surface = has_surface && is_exact(kind);
        for (const Loop& loop : face.loops) {
          if (loop.coedges.empty() && loop.vertex < model.vertices.size() && exact_surface) {
            sc.measured_tolerance = std::max(
                sc.measured_tolerance,
                distance_to(model.surfaces[face.surface], model.vertices[loop.vertex].point));
          }
          for (const CoEdge& ce : loop.coedges) {
            if (!valid(model, ce)) continue;
            const Edge& e = model.edges[ce.edge];
            const bool has_curve = e.curve < model.curves.size();
            const CurveKind ck = has_curve ? model.curves[e.curve].kind : CurveKind::Unsupported;
            if (edge_stamp[ce.edge] != stamp) {
              edge_stamp[ce.edge] = stamp;
              ++sc.edges_by_kind[static_cast<int>(ck)];
              if (has_curve && is_exact(ck) && e.v0 < model.vertices.size() &&
                  e.v1 < model.vertices.size()) {
                const Curve& c = model.curves[e.curve];
                sc.measured_tolerance = std::max(
                    {sc.measured_tolerance, norm(point_at(c, e.t0) - model.vertices[e.v0].point),
                     norm(point_at(c, e.t1) - model.vertices[e.v1].point)});
              }
            }
            if (!(has_curve && is_exact(ck) && exact_surface)) {
              ++sc.unmeasured;
              continue;
            }
            const Curve& c = model.curves[e.curve];
            const Surface& surface = model.surfaces[face.surface];
            for (int k = 0; k <= kSamples; ++k) {
              const double t = e.t0 + (e.t1 - e.t0) * k / kSamples;
              sc.measured_tolerance =
                  std::max(sc.measured_tolerance, distance_to(surface, point_at(c, t)));
            }
          }
        }
        if (kind == SurfaceKind::Plane && face.complete) {
          double twice_area = 0.0;
          if (planar_area(model, face, twice_area) && twice_area < -area_noise) {
            diags.add(Severity::Warning, "brep.face_orientation", face.source, 0,
                      "the loops of planar face " + ref(face.source) +
                          " run the wrong way round for its normal",
                      "the face is read as written. Its solid may come out inside out");
          }
```
*… 15 more lines: [src/brep/check.cpp:310-404](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:310)*
<!-- context:end -->

## Connections
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - `implements` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - `implements` [INFERRED]
- [[Model]] - `references` [EXTRACTED]
- [[ModelCheck]] - `references` [EXTRACTED]
- [[P1.7 validation and measured tolerance]] - `implements` [INFERRED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check_shell()]] - `calls` [EXTRACTED]
- [[distance_to()]] - `calls` [EXTRACTED]
- [[dot()_1]] - `calls` [INFERRED]
- [[is_exact()_1]] - `calls` [INFERRED]
- [[norm()_1]] - `calls` [INFERRED]
- [[number()_3]] - `calls` [EXTRACTED]
- [[planar_area()]] - `calls` [EXTRACTED]
- [[point_at()_2]] - `calls` [EXTRACTED]
- [[ref()_1]] - `calls` [EXTRACTED]
- [[valid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences