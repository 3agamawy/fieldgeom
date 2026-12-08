---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# .TestImporter()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:52)

```cpp
  explicit TestImporter(std::shared_ptr<Seen> seen) : seen_(std::move(seen)) {}
```
<!-- context:end -->

## Connections
- [[Seen_1]] - `references` [EXTRACTED]
- [[TestImporter]] - `method` [EXTRACTED]
- [[shared_ptr_22]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity