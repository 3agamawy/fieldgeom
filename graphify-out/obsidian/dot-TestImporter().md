---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# .TestImporter()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:55)

```cpp
  explicit TestImporter(std::shared_ptr<Seen> seen) : seen_(std::move(seen)) {}
```
<!-- context:end -->

## Connections
- [[Seen_1]] - `references` [EXTRACTED]
- [[TestImporter]] - `method` [EXTRACTED]
- [[shared_ptr_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity