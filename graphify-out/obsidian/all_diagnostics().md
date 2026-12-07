---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Expected Part Data"
location: "L425"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Part_Data
---

# all_diagnostics()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:425](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:425)

```cpp
std::string all_diagnostics(const fg::io::ImportResult& r) {
  std::string out;
  for (const fg::Diagnostic& d : r.diagnostics.items()) {
    if (d.severity == fg::Severity::Info) continue;
    out += "\n  " + d.code + " #" + std::to_string(d.entity_id) + ": " + d.message;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[string_53]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Part_Data