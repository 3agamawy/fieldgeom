---
source_file: "tests/assembly_test.cpp"
type: "code"
community: "Community 30"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_30
---

# RefPart

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[assembly_test.cpp]] · [tests/assembly_test.cpp:54](vscode://file/C:/Users/3agamawy/fieldgeom/tests/assembly_test.cpp:54)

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
- [[box_of()_1]] - `references` [EXTRACTED]
- [[part_6]] - `defines` [EXTRACTED]
- [[path_7]] - `defines` [EXTRACTED]
- [[program_2]] - `defines` [EXTRACTED]
- [[reference()]] - `references` [EXTRACTED]
- [[shared_ptr_8]] - `references` [EXTRACTED]
- [[truth()]] - `references` [EXTRACTED]
- [[uint32_t_20]] - `references` [EXTRACTED]
- [[vector_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_30