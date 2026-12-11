---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Community 185"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# RefPart

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:55)

```cpp
// One placed part of the reference.
struct RefPart {
  std::uint32_t part = 0;
  std::vector<const fg::io::Occurrence*> path;
  std::shared_ptr<const Program> program;
};
```
<!-- context:end -->

## Connections
- [[Occurrence]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[assembly_points()]] - `references` [EXTRACTED]
- [[assembly_test.cpp]] - `contains` [EXTRACTED]
- [[box_of()]] - `references` [EXTRACTED]
- [[part_13]] - `defines` [EXTRACTED]
- [[path_6]] - `defines` [EXTRACTED]
- [[program_4]] - `defines` [EXTRACTED]
- [[reference()]] - `references` [EXTRACTED]
- [[shared_ptr_15]] - `references` [EXTRACTED]
- [[truth()]] - `references` [EXTRACTED]
- [[uint32_t_74]] - `references` [EXTRACTED]
- [[vector_49]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185