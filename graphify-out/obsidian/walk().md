---
source_file: "tests/report_test.cpp"
type: "code"
community: "Python Tools and Fixtures"
location: "L240"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# walk()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report_test.cpp]] · [tests/report_test.cpp:240](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:240)

```cpp
void walk(const fg::io::ImportResult& r, std::uint32_t component, const fg::Transform& to_root,
          Box& box) {
  const fg::io::Component& c = r.assembly.components[component];
  if (c.part >= 0) {
    ++box.placed;
    const fg::brep::Model& m = r.parts[static_cast<std::size_t>(c.part)].model;
    std::vector<fg::Vec3> points;
    for (const fg::brep::Edge& e : m.edges) {
      ASSERT_TRUE(fg::brep::edge_polyline(m, e, 1e-5, points));
    }
    for (const fg::brep::Vertex& v : m.vertices) points.push_back(v.point);
    for (const fg::Vec3& local : points) {
      const fg::Vec3 p = fg::to_world(to_root, local);
      box.min = {std::min(box.min.x, p.x), std::min(box.min.y, p.y), std::min(box.min.z, p.z)};
      box.max = {std::max(box.max.x, p.x), std::max(box.max.y, p.y), std::max(box.max.z, p.z)};
    }
  }
  for (const fg::io::Occurrence& o : c.children) {
    walk(r, o.component, fg::compose(to_root, o.to_parent), box);
  }
}
```
<!-- context:end -->

## Connections
- [[Box_1]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[Transform_1]] - `references` [EXTRACTED]
- [[report_test.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]
- [[walk()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures