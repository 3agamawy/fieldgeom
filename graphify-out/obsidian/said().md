---
source_file: "tests/shape_v1_test.cpp"
type: "code"
community: "Community 217"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# said()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_v1_test.cpp]] · [tests/shape_v1_test.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_v1_test.cpp:47)

```cpp
// The message of the first error with this code. Empty: there is none.
std::string said(const fg::Diagnostics& found, const std::string& code) {
  for (const fg::Diagnostic& d : found.items()) {
    if (d.severity == fg::Severity::Error && d.code == code) return d.message;
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[shape_v1_test.cpp]] - `contains` [EXTRACTED]
- [[string_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217