---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L102"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# write_file()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:102](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:102)

```cpp
void write_file(JsonWriter& j, const FileInfo& f) {
  j.key("file").begin_object();
  j.key("name").text(base_name(f.name));
  j.key("format").text(f.format);
  j.key("bytes").count(f.bytes);
  j.key("lines").count(f.lines);
  j.key("schemas").begin_array(true);
  for (const std::string& s : f.schemas) j.text(s);
  j.end_array();
  j.key("application_protocol").text(f.application_protocol);
  j.key("originating_system").text(f.originating_system);
  j.key("preprocessor").text(f.preprocessor);
  j.key("time_stamp").text(f.time_stamp);
  j.key("complete").flag(f.complete);
  j.end_object();
}
```
<!-- context:end -->

## Connections
- [[FileInfo]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [EXTRACTED]
- [[base_name()]] - `calls` [INFERRED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[report_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer