---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L329"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:329](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:329)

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
    // Where the largest gap of this solid was measured, for the message.
    std::string worst;
    for (Shell& shell : solid.shells) {
      sc.shells.push_back(check_shell(model, shell, scratch, diags));
      for (std::uint32_t fi : shell.faces) {
        if (fi >= model.faces.size()) continue;
        const Face& face = model.faces[fi];
        const bool has_surface = face.surface < model.surfaces.size();
        const SurfaceKind kind =
            has_surface ? model.surfaces[face.surface].kind : SurfaceKind::Unsupported;
        ++sc.faces_by_kind[static_cast<int>(kind)];
        // A freeform surface is measured as a whole, without the face's boundary.
        PatchFace whole;
        PatchSurface patches;
        const bool freeform = has_surface && !is_exact(kind) &&
                              is_freeform(model, model.surfaces[face.surface]) &&
                              patches_of(model, face, patches) == nullptr &&
                              whole.build(std::move(patches), 1.0, {}, 0.0) == nullptr;
        const bool exact_surface = (has_surface && is_exact(kind)) || freeform;
        const auto off = [&](Vec3 p) {
          return freeform ? whole.nearest_untrimmed(p).hi
                          : distance_to(model.surfaces[face.surface], p);
        };
        for (const Loop& loop : face.loops) {
          // A gap that is not a number is no measurement: it is left out.
          const auto gap = [&](double g, const char* first, const SourceRef& a, const char* second,
                               const SourceRef& b) {
            if (g > sc.measured_tolerance && std::isfinite(g)) {
              sc.measured_tolerance = g;
              worst =
                  std::string("between ") + first + " " + ref(a) + " and " + second + " " + ref(b);
            }
          };
          if (loop.coedges.empty() && loop.vertex < model.vertices.size() && exact_surface) {
            const Vertex& alone = model.vertices[loop.vertex];
            gap(off(alone.point), "vertex", alone.source, "the surface of face", face.source);
          }
          for (const CoEdge& ce : loop.coedges) {
            if (!valid(model, ce)) continue;
            const Edge& e = model.edges[ce.edge];
            const bool has_curve = e.curve < model.curves.size();
            const CurveKind ck = has_curve ? model.curves[e.curve].kind : CurveKind::Unsupported;
            const int steps = steps_along(model, e);
            if (edge_stamp[ce.edge] != stamp) {
              edge_stamp[ce.edge] = stamp;
              ++sc.edges_by_kind[static_cast<int>(ck)];
              Vec3 start, end;
              if (steps != 0 && e.v0 < model.vertices.size() && e.v1 < model.vertices.size() &&
                  point_on(model, e, e.t0, start) && point_on(model, e, e.t1, end)) {
                gap(norm(start - model.vertices[e.v0].point), "the curve of edge", e.source,
                    "its first vertex", model.vertices[e.v0].source);
                gap(norm(end - model.vertices[e.v1].point), "the curve of edge", e.source,
                    "its second vertex", model.vertices[e.v1].source);
```
*… 37 more lines: [src/brep/check.cpp:329-445](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:329)*
<!-- context:end -->

## Connections
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - `implements` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - `implements` [INFERRED]
- [[Model_3]] - `references` [EXTRACTED]
- [[ModelCheck]] - `references` [EXTRACTED]
- [[P1.7 validation and measured tolerance]] - `implements` [INFERRED]
- [[PatchFace]] - `references` [INFERRED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check_shell()]] - `calls` [EXTRACTED]
- [[distance_to()]] - `calls` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]
- [[is_exact()]] - `calls` [INFERRED]
- [[is_freeform()]] - `calls` [INFERRED]
- [[number()]] - `calls` [EXTRACTED]
- [[patches_of()]] - `calls` [INFERRED]
- [[planar_area()]] - `calls` [EXTRACTED]
- [[point_on()]] - `calls` [INFERRED]
- [[ref()]] - `calls` [EXTRACTED]
- [[steps_along()]] - `calls` [INFERRED]
- [[valid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117