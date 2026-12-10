---
source_file: "tests/patch_test.cpp"
type: "code"
community: "Community 354"
location: "L824"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_354
---

# two_boxes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_test.cpp]] · [tests/patch_test.cpp:824](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_test.cpp:824)

```cpp
// The box of box.stp and a copy of it moved by `by`, in one shell: exact faces only.
Model two_boxes(const Vec3& by) {
  Model m = import_step("box.stp").parts.at(0).model;
  const Model other = m;
  const auto ns = static_cast<std::uint32_t>(m.surfaces.size());
  const auto nc = static_cast<std::uint32_t>(m.curves.size());
  const auto nv = static_cast<std::uint32_t>(m.vertices.size());
  const auto ne = static_cast<std::uint32_t>(m.edges.size());
  for (Surface s : other.surfaces) {
    s.frame.origin = s.frame.origin + by;
    m.surfaces.push_back(s);
  }
  for (fg::brep::Curve c : other.curves) {
    c.frame.origin = c.frame.origin + by;
    m.curves.push_back(c);
  }
  for (fg::brep::Vertex v : other.vertices) {
    v.point = v.point + by;
    m.vertices.push_back(v);
  }
  for (fg::brep::Edge e : other.edges) {
    e.curve += nc;
    e.v0 += nv;
    e.v1 += nv;
    m.edges.push_back(e);
  }
  for (const std::uint32_t k : other.solids.at(0).shells.at(0).faces) {
    Face f = other.faces[k];
    f.surface += ns;
    for (fg::brep::Loop& loop : f.loops) {
      for (fg::brep::CoEdge& ce : loop.coedges) ce.edge += ne;
      if (loop.vertex != fg::brep::kNoIndex) loop.vertex += nv;
    }
    m.solids[0].shells[0].faces.push_back(static_cast<std::uint32_t>(m.faces.size()));
    m.faces.push_back(f);
  }
  return m;
}
```
<!-- context:end -->

## Connections
- [[Model_26]] - `references` [EXTRACTED]
- [[TEST()_26]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[patch_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_354