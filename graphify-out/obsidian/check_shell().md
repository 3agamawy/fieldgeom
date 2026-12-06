---
source_file: "src/brep/check.cpp"
type: "code"
community: "Web Stack Licences"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# check_shell()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:47)

```cpp
ShellCheck check_shell(Model& m, Shell& shell, Scratch& s, Diagnostics& diags) {
  ShellCheck out;
  out.faces = static_cast<std::uint32_t>(shell.faces.size());
  s.parent.resize(shell.faces.size());
  std::iota(s.parent.begin(), s.parent.end(), 0u);
  std::int64_t chi_extra = 0;
  auto see_vertex = [&](std::uint32_t v) {
    if (v < m.vertices.size() && !s.vertex_seen[v]) {
      s.vertex_seen[v] = 1;
      s.touched_vertices.push_back(v);
    }
  };
  for (std::uint32_t local = 0; local < shell.faces.size(); ++local) {
    const std::uint32_t fi = shell.faces[local];
    if (fi >= m.faces.size()) continue;
    const Face& face = m.faces[fi];
    if (!face.complete) ++out.incomplete_faces;
    bool has_edges = false;
    for (const Loop& loop : face.loops) {
      ++out.loops;
      if (loop.coedges.empty()) {
        see_vertex(loop.vertex);
        continue;
      }
      has_edges = true;
      bool open = false;
      for (std::size_t k = 0; k < loop.coedges.size(); ++k) {
        const CoEdge& ce = loop.coedges[k];
        const CoEdge& next = loop.coedges[(k + 1) % loop.coedges.size()];
        if (!valid(m, ce)) {
          open = true;
          continue;
        }
        const Edge& e = m.edges[ce.edge];
        if (valid(m, next)) {
          const Edge& en = m.edges[next.edge];
          const std::uint32_t end = ce.reversed ? e.v0 : e.v1;
          const std::uint32_t start = next.reversed ? en.v1 : en.v0;
          open = open || end != start;
        } else {
          open = true;
        }
        see_vertex(e.v0);
        see_vertex(e.v1);
        if (s.uses[ce.edge] == 0) {
          s.touched_edges.push_back(ce.edge);
          s.first_face[ce.edge] = local;
        } else {
          s.parent[s.find(local)] = s.find(s.first_face[ce.edge]);
        }
        ++s.uses[ce.edge];
        if (!ce.reversed) ++s.forward[ce.edge];
      }
      if (open && face.complete) {
        ++out.open_loops;
        diags.add(Severity::Error, "brep.open_loop", face.source, 0,
                  "a loop of face " + ref(face.source) +
                      " does not close: its edges do not join "
                      "end to start",
                  "the face has no well-defined boundary there, and the solid is not closed");
      }
    }
    if (!has_edges && face.surface < m.surfaces.size() &&
        m.surfaces[face.surface].kind == SurfaceKind::Torus) {
      chi_extra -= 2;  // a whole torus as one face has a handle of its own
    }
  }
  out.edges = static_cast<std::uint32_t>(s.touched_edges.size());
  out.vertices = static_cast<std::uint32_t>(s.touched_vertices.size());
  for (std::uint32_t e : s.touched_edges) {
    const std::uint32_t n = s.uses[e];
    const std::uint32_t f = s.forward[e];
    const SourceRef& src = m.edges[e].source;
    if (n == 1) {
      ++out.boundary_edges;
      diags.add(Severity::Error, "brep.boundary_edge", src, 0,
                "edge " + ref(src) + " is used by one face only",
                "the shell has a hole along this edge");
    } else if (n > 2) {
      ++out.nonmanifold_edges;
```
*… 61 more lines: [src/brep/check.cpp:47-187](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:47)*
<!-- context:end -->

## Connections
- [[Diagnostics]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Shell]] - `references` [EXTRACTED]
- [[ShellCheck]] - `references` [EXTRACTED]
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()_2]] - `calls` [EXTRACTED]
- [[ref()_1]] - `calls` [EXTRACTED]
- [[valid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences