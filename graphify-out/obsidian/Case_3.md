---
source_file: "tests/oracle_test.cpp"
type: "code"
community: "Community 256"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_256
---

# Case

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[oracle_test.cpp]] · [tests/oracle_test.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/tests/oracle_test.cpp:55)

```cpp
struct Case {
  const char* id;           // SolidCraft's name of the case
  double volume;            // their volume_mm3
  double lo[3], hi[3];      // their bbox
  NodeId (*build)(Graph&);  // the part, built here; a tool that cuts through reaches 1 mm beyond
};
```
<!-- context:end -->

## Connections
- [[file_of()]] - `references` [EXTRACTED]
- [[hi_12]] - `defines` [EXTRACTED]
- [[id_11]] - `defines` [EXTRACTED]
- [[lo_13]] - `defines` [EXTRACTED]
- [[oracle_test.cpp]] - `contains` [EXTRACTED]
- [[volume]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_256