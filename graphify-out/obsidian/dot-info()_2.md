---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# .info()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:56)

```cpp
  fg::io::ImporterInfo info() const override { return {"TEST", {"tst"}, "1"}; }
```
<!-- context:end -->

## Connections
- [[ImporterInfo]] - `references` [EXTRACTED]
- [[TEST()_24]] - `calls` [EXTRACTED]
- [[TestImporter]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity