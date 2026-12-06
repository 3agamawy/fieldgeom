---
source_file: "src/io/report.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L424"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Inspect_Report_Writer
---

# report_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report.cpp]] · [src/io/report.cpp:424](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/report.cpp:424)

```cpp
std::string report_json(const ImportResult& r, const ModelExtent& x) {
  const Totals t = totals_of(r, x);
  JsonWriter j;
  j.begin_object();
  j.key("report_version").integer(kReportVersion);
  write_file(j, r.file);
  write_summary(j, r, x, t);
  write_parts(j, r, x);
  write_assembly(j, r.assembly);
  write_census(j, r);
  write_diagnostics(j, r.diagnostics);
  j.end_object();
  return j.take();
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[JsonWriter]] - `references` [INFERRED]
- [[ModelExtent]] - `references` [EXTRACTED]
- [[P1.11 fg inspect and its stored reports, with bounding boxes in mm]] - `implements` [INFERRED]
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - `rationale_for` [INFERRED]
- [[The inspection tool fg inspect file --json]] - `implements` [INFERRED]
- [[report.cpp]] - `contains` [EXTRACTED]
- [[string_21]] - `references` [EXTRACTED]
- [[totals_of()]] - `calls` [EXTRACTED]
- [[write_assembly()]] - `calls` [EXTRACTED]
- [[write_census()]] - `calls` [EXTRACTED]
- [[write_diagnostics()]] - `calls` [EXTRACTED]
- [[write_file()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]
- [[write_summary()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Inspect_Report_Writer