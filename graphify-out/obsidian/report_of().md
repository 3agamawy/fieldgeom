---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# report_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:40](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:40)

```cpp
std::string report_of(const fg::io::ImportResult& r) {
  return fg::io::report_json(r, fg::io::measure(r));
}
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_37]] - `calls` [EXTRACTED]
- [[api_test.cpp]] - `contains` [EXTRACTED]
- [[string_104]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity