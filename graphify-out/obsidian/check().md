---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L514"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:514](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:514)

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

  join_vertices(model, diags);

  Scratch scratch;
  scratch.uses.assign(model.edges.size(), 0);
  scratch.forward.assign(model.edges.size(), 0);
  scratch.first_face.assign(model.edges.size(), 0);
  scratch.vertex_seen.assign(model.vertices.size(), 0);
  std::vector<std::uint32_t> edge_stamp(model.edges.size(), 0);
  std::uint32_t stamp = 0;
  // The gap of each edge and each vertex. What could not be measured is infinite, and stays so.
  out.edge_gap.assign(model.edges.size(), 0.0);
  out.vertex_gap.assign(model.vertices.size(), 0.0);
  constexpr double kUnmeasured = std::numeric_limits<double>::infinity();
  const auto keep = [](double& at, double g) {
    if (std::isfinite(g)) at = std::max(at, g);
  };

  for (Solid& solid : model.solids) {
    SolidCheck sc;
    ++stamp;
    // Where the largest gap of this solid was measured, for the message.
    std::string worst;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> uses;  // (edge, face) of this solid
    for (Shell& shell : solid.shells) {
      const std::uint32_t turned = turn_loops(model, shell, area_noise, scratch, diags);
      sc.shells.push_back(check_shell(model, shell, scratch, diags));
      sc.shells.back().turned_loops = turned;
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
          if (loop.coedges.empty() && loop.vertex < model.vertices.size()) {
            const Vertex& alone = model.vertices[loop.vertex];
            if (exact_surface) {
              const double g = off(alone.point);
              gap(g, "vertex", alone.source, "the surface of face", face.source);
              keep(out.vertex_gap[loop.vertex], g);
            } else {
              out.vertex_gap[loop.vertex] = kUnmeasured;
```
*… 88 more lines: [src/brep/check.cpp:514-681](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:514)*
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
- [[is_exact()_1]] - `calls` [INFERRED]
- [[is_freeform()]] - `calls` [INFERRED]
- [[join_vertices()]] - `calls` [EXTRACTED]
- [[number()_1]] - `calls` [EXTRACTED]
- [[patches_of()]] - `calls` [INFERRED]
- [[planar_area()]] - `calls` [EXTRACTED]
- [[point_on()]] - `calls` [INFERRED]
- [[ref()]] - `calls` [EXTRACTED]
- [[steps_along()]] - `calls` [INFERRED]
- [[turn_loops()]] - `calls` [EXTRACTED]
- [[valid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117