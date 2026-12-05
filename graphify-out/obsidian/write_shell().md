---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L150"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# write_shell()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:150](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:150)

```cpp
void write_shell(JsonWriter& j, const brep::Shell& shell, const brep::ShellCheck& c) {
  j.begin_object(true);
  j.key("id").count(shell.source.entity_id);
  j.key("void").flag(shell.is_void);
  j.key("closed").flag(c.closed);
  j.key("genus").integer(c.genus);
  j.key("vertices").count(c.vertices);
  j.key("edges").count(c.edges);
  j.key("faces").count(c.faces);
  j.key("loops").count(c.loops);
  j.key("pieces").count(c.pieces);
  j.key("open_loops").count(c.open_loops);
  j.key("boundary_edges").count(c.boundary_edges);
  j.key("nonmanifold_edges").count(c.nonmanifold_edges);
  j.key("misoriented_edges").count(c.misoriented_edges);
  j.key("incomplete_faces").count(c.incomplete_faces);
  j.end_object();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Shell]] - `references` [EXTRACTED]
- [[ShellCheck]] - `references` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer