---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# Slot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:134)

```cpp
// The position of a result on the tape, and a world box that contains the solid it stands for.
struct Slot {
  std::uint32_t at = 0;
  Box3 box = Box3::everything();
};
```
<!-- context:end -->

## Connections
- [[dot-emit()]] - `references` [EXTRACTED]
- [[dot-face_set()]] - `references` [EXTRACTED]
- [[dot-lower()]] - `references` [EXTRACTED]
- [[dot-negate()]] - `references` [EXTRACTED]
- [[dot-primitive()]] - `references` [EXTRACTED]
- [[dot-push()_1]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[at_23]] - `defines` [EXTRACTED]
- [[box_13]] - `defines` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_59]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27