---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 51"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_51
---

# Program

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Program` · in [[program.h]] · [include/fieldgeom/compile/program.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:82)

```cpp
struct Program {
  std::vector<Leaf> leaves;
  std::vector<Instr> tape;  // postfix order: the last instruction is the root
  std::vector<std::shared_ptr<const brep::FaceSet>> face_sets;
  std::vector<InstanceInfo> instances;
  DistanceClass root_class;
  Box3 bounds;  // a world box that contains the whole shape, infinite when it has no end
};
```
<!-- context:end -->

## Connections
- [[dot-Builder()]] - `references` [EXTRACTED]
- [[dot-Checker()]] - `references` [EXTRACTED]
- [[dot-Lowering()]] - `references` [EXTRACTED]
- [[dot-Reference()]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Case_1]] - `references` [EXTRACTED]
- [[Checker]] - `references` [EXTRACTED]
- [[Compiled]] - `references` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[Elements]] - `references` [EXTRACTED]
- [[ElementsElements()]] - `references` [EXTRACTED]
- [[FaceSet]] - `references` [EXTRACTED]
- [[InstanceInfo]] - `references` [EXTRACTED]
- [[Instr]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Loaded]] - `references` [EXTRACTED]
- [[Lowering]] - `references` [EXTRACTED]
- [[Pair]] - `references` [EXTRACTED]
- [[RefPart]] - `references` [EXTRACTED]
- [[Reference]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[bounds_1]] - `defines` [EXTRACTED]
- [[build()]] - `references` [EXTRACTED]
- [[check()_1]] - `references` [EXTRACTED]
- [[closest_point()]] - `references` [EXTRACTED]
- [[compiled()]] - `references` [EXTRACTED]
- [[coverage()]] - `references` [EXTRACTED]
- [[distance_to_true()]] - `references` [EXTRACTED]
- [[evaluate()_1]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `references` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[face_count()]] - `references` [EXTRACTED]
- [[face_sets]] - `defines` [EXTRACTED]
- [[field_range()]] - `references` [EXTRACTED]
- [[instances_2]] - `defines` [EXTRACTED]
- [[leaf_eval()]] - `references` [EXTRACTED]
- [[leaf_range()]] - `references` [EXTRACTED]
- [[leaves]] - `defines` [EXTRACTED]
- [[make_reference_evaluator()]] - `references` [EXTRACTED]
- [[ops()]] - `references` [EXTRACTED]
- [[probe()]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[root_class]] - `defines` [EXTRACTED]
- [[run()_3]] - `references` [EXTRACTED]
- [[sample_leaf()]] - `references` [EXTRACTED]
- [[shared_ptr_16]] - `references` [EXTRACTED]
- [[slice()]] - `references` [EXTRACTED]
- [[tape]] - `defines` [EXTRACTED]
- [[vector_50]] - `references` [EXTRACTED]
- [[witness()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_51