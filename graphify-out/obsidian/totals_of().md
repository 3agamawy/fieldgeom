---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L28"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# totals_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:28](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:28)

```cpp
Totals totals_of(const ImportResult& r, const ModelExtent& x) {
  Totals t;
  for (std::size_t p = 0; p < r.parts.size(); ++p) {
    const Part& part = r.parts[p];
    t.solids += part.model.solids.size();
    t.faces += part.model.faces.size();
    t.edges += part.model.edges.size();
    t.vertices += part.model.vertices.size();
    for (const brep::Face& f : part.model.faces) {
      t.faces_not_exact += brep::is_exact(part.model, f) ? 0 : 1;
    }
    t.measured_tolerance = std::max(t.measured_tolerance, part.check.measured_tolerance);
    for (const brep::SolidCheck& c : part.check.solids) {
      t.shells += c.shells.size();
      t.closed_solids += closed(c) ? 1 : 0;
      for (const brep::ShellCheck& s : c.shells) t.open_shells += s.closed ? 0 : 1;
      for (int k = 0; k < brep::kSurfaceKindCount; ++k) t.faces_by_kind[k] += c.faces_by_kind[k];
      for (int k = 0; k < brep::kCurveKindCount; ++k) t.edges_by_kind[k] += c.edges_by_kind[k];
      t.unmeasured += c.unmeasured;
    }
    if (p < x.solids.size()) {
      for (const brep::Extent& e : x.solids[p]) {
        t.faces_beyond_edges += e.faces_beyond_edges;
        t.edges_not_measured += e.edges_not_measured;
      }
    }
  }
  return t;
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[ModelExtent]] - `references` [EXTRACTED]
- [[Totals]] - `references` [EXTRACTED]
- [[closed()]] - `calls` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_json()]] - `calls` [EXTRACTED]
- [[report_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer