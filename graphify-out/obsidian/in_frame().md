---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 154"
location: "L385"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# in_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:385](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:385)

```cpp
Model in_frame(const Model& model, std::uint32_t solid, const Frame3& frame) {
  Model o;
  const auto turned = [&](Vec3 d) {
    return Vec3{dot(d, frame.x), dot(d, frame.y), dot(d, frame.z)};
  };
  const auto moved = [&](const Frame3& f) {
    return Frame3{to_local(frame, f.origin), turned(f.x), turned(f.y), turned(f.z)};
  };
  // Copies an element when it is met for the first time. `where` says where each one went.
  const auto take = [](std::vector<std::uint32_t>& where, std::uint32_t i, const auto& from,
                       auto& to) {
    if (where.empty()) where.assign(from.size(), kNoIndex);
    if (i >= from.size() || where[i] != kNoIndex) return false;
    where[i] = static_cast<std::uint32_t>(to.size());
    to.push_back(from[i]);
    return true;
  };
  const auto now = [](const std::vector<std::uint32_t>& where, std::uint32_t i) {
    return i < where.size() ? where[i] : kNoIndex;
  };
  std::vector<std::uint32_t> vertices;
  std::vector<std::uint32_t> edges;
  std::vector<std::uint32_t> curves;
  std::vector<std::uint32_t> splines;
  std::vector<std::uint32_t> spline_surfaces;
  const auto vertex = [&](std::uint32_t i) {
    if (take(vertices, i, model.vertices, o.vertices)) {
      o.vertices.back().point = to_local(frame, o.vertices.back().point);
    }
    return now(vertices, i);
  };
  const auto curve = [&](std::uint32_t i) {
    if (take(curves, i, model.curves, o.curves)) {
      Curve& k = o.curves.back();
      k.frame = moved(k.frame);
      if (take(splines, k.spline, model.splines, o.splines)) {
        for (Vec3& p : o.splines.back().points) p = to_local(frame, p);
      }
      k.spline = now(splines, k.spline);
    }
    return now(curves, i);
  };
  const auto edge = [&](std::uint32_t i) {
    if (take(edges, i, model.edges, o.edges)) {
      Edge& e = o.edges.back();
      e.v0 = vertex(e.v0);
      e.v1 = vertex(e.v1);
      e.curve = curve(e.curve);
    }
    return now(edges, i);
  };
  Solid s = model.solids[solid];
  for (Shell& shell : s.shells) {
    for (std::uint32_t& index : shell.faces) {
      Face f = model.faces[index];
      if (f.surface < model.surfaces.size()) {
        Surface t = model.surfaces[f.surface];
        t.frame = moved(t.frame);
        t.boxed = false;  // the box does not turn with the part
        if (t.kind == SurfaceKind::BSpline) {
          if (take(spline_surfaces, t.spline, model.spline_surfaces, o.spline_surfaces)) {
            for (Vec3& p : o.spline_surfaces.back().points) p = to_local(frame, p);
          }
          t.spline = now(spline_surfaces, t.spline);
        } else if (t.kind == SurfaceKind::Revolution || t.kind == SurfaceKind::Extrusion) {
          t.curve = curve(t.curve);
        }
        f.surface = static_cast<std::uint32_t>(o.surfaces.size());
        o.surfaces.push_back(t);
      }
      for (Loop& l : f.loops) {
        if (l.coedges.empty()) l.vertex = vertex(l.vertex);
        for (CoEdge& c : l.coedges) c.edge = edge(c.edge);
      }
      index = static_cast<std::uint32_t>(o.faces.size());
      o.faces.push_back(std::move(f));
    }
  }
  o.solids.push_back(std::move(s));
  return o;
```
*… 1 more lines: [src/brep/fingerprint.cpp:385-465](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:385)*
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Model_10]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [INFERRED]
- [[TEST()_23]] - `calls` [INFERRED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154