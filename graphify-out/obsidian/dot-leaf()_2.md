---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 25"
location: "L402"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_25
---

# .leaf()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:402](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:402)

```cpp
  void leaf(const Shape& s, std::uint32_t from, bool flip, f::Op op) {
    f::Step step = step_of(s, out_.centre);
    step.open = flip && bounded_ ? open_faces(s) : 0;
    step.flip = flip ? 1 : 0;
    step.op = op;
    out_.steps.push_back(step);
    out_.from.push_back(from);
  }
```
<!-- context:end -->

## Connections
- [[dot-add()_6]] - `calls` [EXTRACTED]
- [[dot-join()_1]] - `calls` [EXTRACTED]
- [[dot-open_faces()]] - `calls` [EXTRACTED]
- [[Maker]] - `method` [EXTRACTED]
- [[Op_5]] - `references` [EXTRACTED]
- [[Shape_1]] - `references` [EXTRACTED]
- [[step_of()]] - `calls` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_25