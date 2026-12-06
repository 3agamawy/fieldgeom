---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Real Files Tests"
location: "L87"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# margin

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:87](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:87)

```cpp
  // How far the nearest part's closest point is from every other part. Positive: that point is
  // on the surface of the assembly, so `value` is the true signed distance. Zero or negative: it
  // lies on or in another part, a contact.
  double margin = 0.0;
```
<!-- context:end -->

## Connections
- [[Truth]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests