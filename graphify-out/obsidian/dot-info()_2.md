---
source_file: "tests/api_test.cpp"
type: "code"
community: "Importer Registry Tests"
location: "L43"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# .info()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:43](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:43)

```cpp
  fg::io::ImporterInfo info() const override { return {"TEST", {"tst"}, "1"}; }
```
<!-- context:end -->

## Connections
- [[ImporterInfo]] - `references` [EXTRACTED]
- [[TestImporter]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests