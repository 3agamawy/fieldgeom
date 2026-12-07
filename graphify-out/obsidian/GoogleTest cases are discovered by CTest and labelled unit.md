---
source_file: "tests/CMakeLists.txt"
type: "concept"
community: "Community 36"
location: "L66"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_36
---

# GoogleTest cases are discovered by CTest and labelled unit

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[testsCMakeLists.txt|tests/CMakeLists.txt]] · [tests/CMakeLists.txt:64-66](vscode://file/C:/Users/3agamawy/fieldgeom/tests/CMakeLists.txt:64)

```cmake
# The tool itself, as a user starts it: what `fg inspect --json` prints is the stored report,
# byte for byte, and its exit code says whether the model has errors.
foreach(case "box:0" "assembly_nauo:0" "box_bspline:0" "box_missing_face:2")
```
<!-- context:end -->

## Connections
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - `references` [INFERRED]
- [[testsCMakeLists.txt]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36