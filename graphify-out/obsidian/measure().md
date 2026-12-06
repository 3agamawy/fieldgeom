---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L364"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# measure()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:364](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:364)

```cpp
ModelExtent measure(const ImportResult& r, double chord_tolerance) {
  ModelExtent out;
  out.chord_tolerance = chord_tolerance;
  std::vector<std::vector<brep::Reach>> reach(r.parts.size());
  out.solids.resize(r.parts.size());
  for (std::size_t p = 0; p < r.parts.size(); ++p) {
    const brep::Model& m = r.parts[p].model;
    for (const brep::Solid& s : m.solids) {
      reach[p].push_back(brep::reach_of(m, s, chord_tolerance));
      out.solids[p].push_back(brep::extent_of(reach[p].back(), Transform{}));
    }
  }
  // Every part wherever the assembly places it. A part that is placed very often is taken by
  // the corners of its solids' boxes once the budget is spent.
  std::uint64_t budget = kPlacingBudget;
  std::vector<char> placed(r.parts.size(), 0);
  const auto place = [&](std::size_t p, const Transform& t) {
    placed[p] = 1;
    if (!reach[p].empty()) ++out.placed_parts;
    for (std::size_t s = 0; s < reach[p].size(); ++s) {
      const brep::Reach& rc = reach[p][s];
      const std::uint64_t cost = rc.points.size() + 8 * rc.arcs.size() + 1;
      if (cost <= budget) {
        budget -= cost;
        brep::merge(out.total, brep::extent_of(rc, t));
        continue;
      }
      out.tight = false;
      const brep::Extent& own = out.solids[p][s];
      if (!own.valid) continue;
      brep::Reach corners;
      for (int i = 0; i < 8; ++i) {
        corners.points.push_back({(i & 1) ? own.max.x : own.min.x, (i & 2) ? own.max.y : own.min.y,
                                  (i & 4) ? own.max.z : own.min.z});
      }
      brep::merge(out.total, brep::extent_of(corners, t));
    }
  };
  out.complete = visit(r.assembly, kMaxNodes, [&](const Placed& node) {
    const std::int32_t part = r.assembly.components[node.component].part;
    if (part >= 0 && static_cast<std::size_t>(part) < r.parts.size()) {
      place(static_cast<std::size_t>(part), node.to_root);
    }
  });
  // A part that no component places stands where it is.
  for (std::size_t p = 0; p < r.parts.size(); ++p) {
    if (!placed[p]) place(p, Transform{});
  }
  // The counts of the total take every solid once, however often it is placed.
  out.total.faces_beyond_edges = 0;
  out.total.edges_not_measured = 0;
  for (const std::vector<brep::Extent>& part : out.solids) {
    for (const brep::Extent& e : part) {
      out.total.faces_beyond_edges += e.faces_beyond_edges;
      out.total.edges_not_measured += e.edges_not_measured;
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[ModelExtent]] - `references` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[visit()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer