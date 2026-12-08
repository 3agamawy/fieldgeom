---
source_file: "tests/api_test.cpp"
type: "code"
community: "Diagnostic Severity"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostic_Severity
---

# Seen

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:45](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:45)

```cpp
// What a test importer did, seen from the test.
struct Seen {
  std::promise<void> started;
  std::atomic<bool> cancelled{false};
  std::atomic<bool> finished{false};
};
```
<!-- context:end -->

## Connections
- [[dot-TestImporter()]] - `references` [EXTRACTED]
- [[TestImporter]] - `references` [EXTRACTED]
- [[api_test.cpp]] - `contains` [EXTRACTED]
- [[atomic_1]] - `references` [EXTRACTED]
- [[cancelled_3]] - `defines` [EXTRACTED]
- [[finished]] - `defines` [EXTRACTED]
- [[promise]] - `references` [EXTRACTED]
- [[started]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostic_Severity