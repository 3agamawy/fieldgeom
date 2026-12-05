---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# write_parts()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:169](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:169)

```cpp
void write_parts(JsonWriter& j, const ImportResult& r, const ModelExtent& x) {
  j.key("parts").begin_array();
  for (std::size_t p = 0; p < r.parts.size(); ++p) {
    const Part& part = r.parts[p];
    j.begin_object();
    j.key("name").text(part.name);
    source(j, part.source);
    j.key("units").begin_object(true);
    j.key("length").text(part.units.length_name);
    j.key("length_to_mm").number(part.units.length_to_mm);
    j.key("angle").text(part.units.angle_name);
    j.key("angle_to_rad").number(part.units.angle_to_rad);
    j.key("stated").flag(part.units.stated);
    j.end_object();
    j.key("stated_tolerance_mm");
    if (part.stated_tolerance < 0.0) {
      j.null();
    } else {
      j.number(part.stated_tolerance);
    }
    j.key("measured_tolerance_mm").number(part.check.measured_tolerance);
    j.key("faces").count(part.model.faces.size());
    j.key("edges").count(part.model.edges.size());
    j.key("vertices").count(part.model.vertices.size());
    j.key("solids").begin_array();
    for (std::size_t s = 0; s < part.model.solids.size(); ++s) {
      const brep::Solid& solid = part.model.solids[s];
      static const brep::SolidCheck kNoCheck;
      const brep::SolidCheck& c = s < part.check.solids.size() ? part.check.solids[s] : kNoCheck;
      static const brep::Extent kNoExtent;
      const brep::Extent& e =
          p < x.solids.size() && s < x.solids[p].size() ? x.solids[p][s] : kNoExtent;
      j.begin_object();
      j.key("name").text(solid.name);
      source(j, solid.source);
      j.key("closed").flag(closed(c));
      j.key("box_mm");
      box(j, e);
      j.key("faces_beyond_edges").count(e.faces_beyond_edges);
      j.key("edges_not_measured").count(e.edges_not_measured);
      j.key("measured_tolerance_mm").number(c.measured_tolerance);
      j.key("edge_uses_not_measured_for_tolerance").count(c.unmeasured);
      j.key("faces_by_kind");
      faces_by_kind(j, c.faces_by_kind);
      j.key("edges_by_kind");
      edges_by_kind(j, c.edges_by_kind);
      j.key("shells").begin_array();
      for (std::size_t k = 0; k < solid.shells.size() && k < c.shells.size(); ++k) {
        write_shell(j, solid.shells[k], c.shells[k]);
      }
      j.end_array();
      j.end_object();
    }
    j.end_array();
    j.end_object();
  }
  j.end_array();
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[ModelExtent]] - `references` [EXTRACTED]
- [[box()_1]] - `calls` [EXTRACTED]
- [[closed()]] - `calls` [EXTRACTED]
- [[edges_by_kind()]] - `calls` [EXTRACTED]
- [[faces_by_kind()]] - `calls` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_json()]] - `calls` [EXTRACTED]
- [[source()]] - `calls` [EXTRACTED]
- [[write_shell()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer