---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# write_summary()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:119)

```cpp
void write_summary(JsonWriter& j, const ImportResult& r, const ModelExtent& x, const Totals& t) {
  j.key("summary").begin_object();
  j.key("parts").count(r.parts.size());
  j.key("solids").count(t.solids);
  j.key("solids_closed").count(t.closed_solids);
  j.key("faces").count(t.faces);
  j.key("edges").count(t.edges);
  j.key("vertices").count(t.vertices);
  j.key("faces_by_kind");
  faces_by_kind(j, t.faces_by_kind);
  j.key("edges_by_kind");
  edges_by_kind(j, t.edges_by_kind);
  j.key("faces_not_exact").count(t.faces_not_exact);
  j.key("measured_tolerance_mm").number(t.measured_tolerance);
  j.key("edge_uses_not_measured_for_tolerance").count(t.unmeasured);
  j.key("box_mm");
  box(j, x.total);
  j.key("box").begin_object();
  j.key("spline_tolerance_mm").number(x.chord_tolerance);
  j.key("faces_beyond_edges").count(t.faces_beyond_edges);
  j.key("edges_not_measured").count(t.edges_not_measured);
  j.key("placed_parts").count(x.placed_parts);
  j.key("tight").flag(x.tight);
  j.key("complete").flag(x.complete);
  j.end_object();
  j.key("errors").count(r.diagnostics.total(Severity::Error));
  j.key("warnings").count(r.diagnostics.total(Severity::Warning));
  j.key("infos").count(r.diagnostics.total(Severity::Info));
  j.end_object();
}
```
<!-- context:end -->

## Connections
- [[dot-total()]] - `calls` [INFERRED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[ModelExtent]] - `references` [EXTRACTED]
- [[Totals]] - `references` [EXTRACTED]
- [[box()_1]] - `calls` [EXTRACTED]
- [[edges_by_kind()]] - `calls` [EXTRACTED]
- [[faces_by_kind()]] - `calls` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer