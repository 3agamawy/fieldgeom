---
source_file: "src/core/diagnostic.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L7"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[diagnostic.cpp]] · [src/core/diagnostic.cpp:7](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/diagnostic.cpp:7)

```cpp
const char* to_string(Severity s) noexcept {
  switch (s) {
    case Severity::Info:
      return "info";
    case Severity::Warning:
      return "warning";
    case Severity::Error:
      return "error";
  }
  return "unknown";
}
```
<!-- context:end -->

## Connections
- [[Severity]] - `references` [EXTRACTED]
- [[diagnostic.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity