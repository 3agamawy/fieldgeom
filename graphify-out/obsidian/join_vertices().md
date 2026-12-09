---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L246"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# join_vertices()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:246](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:246)

```cpp
// A file may write one corner twice, as two vertices at the same place. Where a loop comes to the
// one and goes on from the other, they are made one. The place may differ by rounding only.
void join_vertices(Model& m, Diagnostics& diags) {
  std::vector<std::uint32_t> one(m.vertices.size());
  std::iota(one.begin(), one.end(), 0u);
  const auto find = [&one](std::uint32_t v) {
    while (one[v] != v) v = one[v] = one[one[v]];
    return v;
  };
  bool any = false;
  for (const Face& face : m.faces) {
    for (const Loop& loop : face.loops) {
      for (std::size_t k = 0; k < loop.coedges.size(); ++k) {
        const CoEdge& ce = loop.coedges[k];
        const CoEdge& next = loop.coedges[(k + 1) % loop.coedges.size()];
        if (!valid(m, ce) || !valid(m, next)) continue;
        std::uint32_t a = ce.reversed ? m.edges[ce.edge].v0 : m.edges[ce.edge].v1;
        std::uint32_t b = next.reversed ? m.edges[next.edge].v1 : m.edges[next.edge].v0;
        if (a >= one.size() || b >= one.size()) continue;
        a = find(a);
        b = find(b);
        const Vec3 at = m.vertices[a].point;
        if (a == b || !(norm(m.vertices[b].point - at) <= 1e-9 * (1.0 + norm(at)))) continue;
        one[std::max(a, b)] = std::min(a, b);
        any = true;
        diags.add(Severity::Warning, "brep.coincident_vertices", face.source, 0,
                  "a loop of face " + ref(face.source) + " comes to vertex " +
                      ref(m.vertices[a].source) + " and goes on from vertex " +
                      ref(m.vertices[b].source) + ", which is at the same place",
                  "they are read as one vertex");
      }
    }
  }
  if (!any) return;
  for (Edge& e : m.edges) {
    if (e.v0 < one.size()) e.v0 = find(e.v0);
    if (e.v1 < one.size()) e.v1 = find(e.v1);
  }
  for (Face& face : m.faces) {
    for (Loop& loop : face.loops) {
      if (loop.vertex < one.size()) loop.vertex = find(loop.vertex);
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Diagnostics]] - `references` [EXTRACTED]
- [[Model_7]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()]] - `calls` [EXTRACTED]
- [[ref()]] - `calls` [EXTRACTED]
- [[valid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117