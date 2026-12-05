---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L269"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# write_census()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:269](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:269)

```cpp
void write_census(JsonWriter& j, const ImportResult& r) {
  j.key("census").begin_array();
  for (const CensusEntry& c : r.census) {
    j.begin_object(true);
    j.key("type").text(c.type);
    j.key("treatment").text(to_string(c.treatment));
    j.key("kind").text(c.kind);
    j.key("count").count(c.count);
    j.key("used").count(c.used);
    j.key("ignored").count(c.ignored);
    j.key("reported").count(c.reported);
    j.end_object();
  }
  j.end_array();
  j.key("accounting").begin_object(true);
  j.key("instances").count(r.accounting.instances);
  j.key("used").count(r.accounting.used);
  j.key("ignored").count(r.accounting.ignored);
  j.key("reported").count(r.accounting.reported);
  j.end_object();
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_json()]] - `calls` [EXTRACTED]
- [[to_string()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer