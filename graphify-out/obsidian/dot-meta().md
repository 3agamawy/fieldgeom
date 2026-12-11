---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .meta()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:62](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:62)

```cpp
  const JsonValue& meta(const char* name) const { return *header.get("meta")->get(name); }
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[Unpacked]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43