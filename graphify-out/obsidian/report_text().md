---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L439"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# report_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:439](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:439)

```cpp
std::string report_text(const ImportResult& r, const ModelExtent& x) {
  const Totals t = totals_of(r, x);
  const FileInfo& f = r.file;
  std::string o;
  const auto line = [&](const std::string& s) { o += s + "\n"; };

  line(std::string(base_name(f.name)) + ": " + f.format +
       (f.application_protocol.empty() ? "" : ", " + f.application_protocol) + ", " +
       many(r.accounting.instances, "instance", "instances") + " on " +
       many(f.lines, "line", "lines") + ", " + many(f.bytes, "byte", "bytes"));
  if (!f.originating_system.empty() || !f.preprocessor.empty()) {
    line("  written by: " + f.originating_system +
         (f.preprocessor.empty() ? "" : " (" + f.preprocessor + ")"));
  }
  for (const std::string& s : f.schemas) line("  schema: " + s);
  if (!f.complete) line("  THE FILE IS NOT COMPLETE: its end was not reached in good order");
  if (r.cancelled) line("  READING WAS CANCELLED: this report is not complete");

  line("");
  line("Model: " + many(r.parts.size(), "part", "parts") + ", " +
       many(t.solids, "solid", "solids") + " (" + std::to_string(t.closed_solids) + " closed), " +
       many(t.faces, "face", "faces") + ", " + many(t.edges, "edge", "edges") + ", " +
       many(t.vertices, "vertex", "vertices"));
  line("  faces: " + kinds(t.faces_by_kind, brep::kSurfaceKindCount, surface_name));
  line("  edges: " + kinds(t.edges_by_kind, brep::kCurveKindCount, curve_name));
  if (t.faces_not_exact != 0) {
    line("  " + many(t.faces_not_exact, "face is", "faces are") +
         " not evaluated exactly yet (a surface or an edge curve that is read later)");
  }
  line("  bounding box (mm): " + box_text(x.total));
  if (x.total.valid) {
    line("    of vertices and edges: exact along lines, circles and ellipses, within " +
         num(x.chord_tolerance) + " mm along B-spline edges");
  }
  if (t.faces_beyond_edges != 0) {
    line("    " + many(t.faces_beyond_edges, "face", "faces") +
         " on spheres, tori or surfaces that are not exact can reach beyond their edges:" +
         " the box may be too small");
  }
  if (t.edges_not_measured != 0) {
    line("    " + many(t.edges_not_measured, "edge", "edges") +
         " could not be measured: only their ends are in the box");
  }
  if (!x.tight) line("    so much is placed that the total box may be too large");
  if (!x.complete) line("    the assembly has more nodes than were visited: the box is partial");
  line("  largest gap measured between pieces the file joins: " + small(t.measured_tolerance) +
       " mm");

  line("");
  line("Parts:");
  if (r.parts.empty()) line("  none");
  for (std::size_t p = 0; p < r.parts.size(); ++p) {
    const Part& part = r.parts[p];
    line("  " + std::to_string(p + 1) + ". \"" + part.name + "\"  #" +
         std::to_string(part.source.entity_id) + " " + std::string(part.source.entity_type));
    line("     units: " + part.units.length_name + " (1 = " + small(part.units.length_to_mm) +
         " mm), " + part.units.angle_name +
         (part.units.stated ? "" : "  NOT STATED BY THE FILE: assumed"));
    line("     tolerance: " +
         (part.stated_tolerance < 0.0 ? std::string("not stated")
                                      : "stated " + small(part.stated_tolerance) + " mm") +
         ", measured " + small(part.check.measured_tolerance) + " mm");
    for (std::size_t s = 0; s < part.model.solids.size(); ++s) {
      const brep::Solid& solid = part.model.solids[s];
      std::string text =
          "     solid \"" + solid.name + "\" #" + std::to_string(solid.source.entity_id) + ": ";
      if (s < part.check.solids.size()) {
        const brep::SolidCheck& c = part.check.solids[s];
        text += closed(c) ? "closed" : "NOT CLOSED";
        if (!c.shells.empty() && c.shells[0].genus >= 0) {
          text += ", genus " + std::to_string(c.shells[0].genus);
        }
        if (c.shells.size() > 1) text += ", " + many(c.shells.size() - 1, "void", "voids");
        std::uint64_t faces = 0;
        std::uint64_t edges = 0;
        for (const brep::ShellCheck& sh : c.shells) {
          faces += sh.faces;
          edges += sh.edges;
        }
        text += ", " + many(faces, "face", "faces") + ", " + many(edges, "edge", "edges");
```
*… 69 more lines: [src/io/report.cpp:439-587](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:439)*
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[dot-total()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [INFERRED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[ModelExtent]] - `references` [EXTRACTED]
- [[The inspection tool fg inspect file --json]] - `implements` [INFERRED]
- [[base_name()]] - `calls` [INFERRED]
- [[box_text()]] - `calls` [EXTRACTED]
- [[closed()]] - `calls` [EXTRACTED]
- [[kinds()_1]] - `calls` [EXTRACTED]
- [[many()]] - `calls` [EXTRACTED]
- [[num()]] - `calls` [EXTRACTED]
- [[point()]] - `calls` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[small()]] - `calls` [EXTRACTED]
- [[string_13]] - `references` [EXTRACTED]
- [[to_string()_1]] - `calls` [INFERRED]
- [[totals_of()]] - `calls` [EXTRACTED]
- [[visit()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer