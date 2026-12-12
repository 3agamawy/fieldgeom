---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L286"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# Case

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:286](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:286)

```cpp
// ------------------------------------------------------------------------- two GPUs, two ways
struct Case {
  std::string name;
  fg::graph::Shape shape;
  fg::compile::Formula formula;
  fg::boundary::Table table;
  std::vector<brick::Pose> poses;  // half of the runs from above, half from all sides
};
```
<!-- context:end -->

## Connections
- [[Formula_15]] - `references` [EXTRACTED]
- [[Pose]] - `references` [EXTRACTED]
- [[Shape_27]] - `references` [EXTRACTED]
- [[Table]] - `references` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[formula_14]] - `defines` [EXTRACTED]
- [[load()_3]] - `references` [EXTRACTED]
- [[name_43]] - `defines` [EXTRACTED]
- [[poses_5]] - `defines` [EXTRACTED]
- [[prepare()_2]] - `references` [EXTRACTED]
- [[shape_26]] - `defines` [EXTRACTED]
- [[steady()_1]] - `references` [EXTRACTED]
- [[string_135]] - `references` [EXTRACTED]
- [[table_2]] - `defines` [EXTRACTED]
- [[vector_154]] - `references` [EXTRACTED]
- [[versions()]] - `references` [EXTRACTED]
- [[whole()_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69