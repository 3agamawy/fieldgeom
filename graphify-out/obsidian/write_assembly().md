---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L228"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# write_assembly()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:228](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:228)

```cpp
void write_assembly(JsonWriter& j, const Assembly& a) {
  j.key("assembly").begin_object();
  j.key("roots").begin_array(true);
  for (std::uint32_t root : a.roots) j.count(root);
  j.end_array();
  j.key("components").begin_array();
  for (const Component& c : a.components) {
    j.begin_object(c.children.empty());
    j.key("name").text(c.name);
    source(j, c.source);
    j.key("part");
    if (c.part < 0) {
      j.null();
    } else {
      j.integer(c.part);
    }
    j.key("children").begin_array();
    for (const Occurrence& o : c.children) {
      j.begin_object(true);
      j.key("component").count(o.component);
      j.key("name").text(o.name);
      source(j, o.source);
      j.key("to_parent").begin_object();
      j.key("origin");
      vec(j, o.to_parent.origin);
      j.key("x");
      vec(j, o.to_parent.x);
      j.key("y");
      vec(j, o.to_parent.y);
      j.key("z");
      vec(j, o.to_parent.z);
      j.end_object();
      j.end_object();
    }
    j.end_array();
    j.end_object();
  }
  j.end_array();
  j.end_object();
}
```
<!-- context:end -->

## Connections
- [[Assembly]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_json()]] - `calls` [EXTRACTED]
- [[source()]] - `calls` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer