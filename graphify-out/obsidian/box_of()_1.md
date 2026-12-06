---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# box_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:118](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:118)

```cpp
Box3 box_of(const std::vector<RefPart>& parts) {
  Box3 all = parts.at(0).program->bounds;
  for (const RefPart& part : parts) all = fg::hull(all, part.program->bounds);
  return all;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[RefPart]] - `references` [EXTRACTED]
- [[assembly_points()]] - `calls` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[vector_38]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts