---
source_file: "tests/api_test.cpp"
type: "code"
community: "Importer Registry Tests"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Importer_Registry_Tests
---

# .TestImporter()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[api_test.cpp]] · [tests/api_test.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/tests/api_test.cpp:51)

```cpp
  explicit TestImporter(std::shared_ptr<Seen> seen) : seen_(std::move(seen)) {}
```
<!-- context:end -->

## Connections
- [[Seen]] - `references` [EXTRACTED]
- [[TestImporter]] - `method` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Importer_Registry_Tests