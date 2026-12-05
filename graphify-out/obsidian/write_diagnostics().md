---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L291"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# write_diagnostics()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:291](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:291)

```cpp
void write_diagnostics(JsonWriter& j, const Diagnostics& d) {
  j.key("diagnostics").begin_object();
  j.key("by_code").begin_array();
  for (const Diagnostics::CodeCount& c : d.by_code()) {
    j.begin_object(true);
    j.key("code").text(c.code);
    j.key("count").count(c.total);
    j.key("listed").count(c.kept);
    j.end_object();
  }
  j.end_array();
  j.key("items").begin_array();
  for (const Diagnostic& i : d.items()) {
    j.begin_object(true);
    j.key("severity").text(to_string(i.severity));
    j.key("code").text(i.code);
    j.key("id").count(i.entity_id);
    j.key("type").text(i.entity_type);
    j.key("line").count(i.line);
    j.key("message").text(i.message);
    j.key("effect").text(i.effect);
    j.end_object();
  }
  j.end_array();
  j.end_object();
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_json()]] - `calls` [EXTRACTED]
- [[to_string()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer