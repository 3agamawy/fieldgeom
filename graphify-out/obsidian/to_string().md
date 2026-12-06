---
source_file: "src/io/importer.cpp"
type: "code"
community: "Inspect Report Writer"
location: "L5"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Inspect_Report_Writer
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[importer.cpp]] · [src/io/importer.cpp:5](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/importer.cpp:5)

```cpp
const char* to_string(Treatment t) noexcept {
  switch (t) {
    case Treatment::Read:
      return "read";
    case Treatment::Ignored:
      return "ignored";
    case Treatment::Deferred:
      return "deferred";
    case Treatment::Unsupported:
      return "unsupported";
    case Treatment::Unknown:
      return "unknown";
  }
  return "unknown";
}
```
<!-- context:end -->

## Connections
- [[Treatment]] - `references` [EXTRACTED]
- [[importer.cpp]] - `contains` [EXTRACTED]
- [[report_text()]] - `calls` [INFERRED]
- [[write_census()]] - `calls` [INFERRED]
- [[write_diagnostics()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Inspect_Report_Writer