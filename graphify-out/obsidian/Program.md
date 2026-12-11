---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 90"
location: "L109"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_90
---

# Program

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Program` · in [[program.h]] · [include/fieldgeom/compile/program.h:109](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:109)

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
- [[dot-Builder()_2]] - `references` [EXTRACTED]
- [[dot-Checker()]] - `references` [EXTRACTED]
- [[dot-Finder()]] - `references` [EXTRACTED]
- [[dot-Lowering()]] - `references` [EXTRACTED]
- [[dot-Maker()]] - `references` [EXTRACTED]
- [[dot-Quick()]] - `references` [EXTRACTED]
- [[dot-Reference()]] - `references` [EXTRACTED]
- [[dot-create()_2]] - `references` [EXTRACTED]
- [[dot-draw()]] - `references` [EXTRACTED]
- [[dot-exact()_1]] - `references` [EXTRACTED]
- [[dot-field()_1]] - `references` [EXTRACTED]
- [[dot-forget()_1]] - `references` [EXTRACTED]
- [[dot-in_parts()]] - `references` [EXTRACTED]
- [[dot-make()]] - `references` [EXTRACTED]
- [[dot-simple()]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Builder_1]] - `references` [EXTRACTED]
- [[Case_1]] - `references` [EXTRACTED]
- [[Checker]] - `references` [EXTRACTED]
- [[Compiled]] - `references` [EXTRACTED]
- [[DesignFaces]] - `references` [EXTRACTED]
- [[DesignFacesDesignFaces()]] - `references` [EXTRACTED]
- [[DesignFacesget()]] - `references` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[Elements]] - `references` [EXTRACTED]
- [[ElementsElements()]] - `references` [EXTRACTED]
- [[FaceSet]] - `references` [EXTRACTED]
- [[Held]] - `references` [EXTRACTED]
- [[InstanceInfo]] - `references` [EXTRACTED]
- [[Instr]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Loaded]] - `references` [EXTRACTED]
- [[Lowering]] - `references` [EXTRACTED]
- [[Maker]] - `references` [EXTRACTED]
- [[Pair]] - `references` [EXTRACTED]
- [[RefPart]] - `references` [EXTRACTED]
- [[Reference]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[Stands]] - `references` [EXTRACTED]
- [[Table]] - `references` [EXTRACTED]
- [[Version_1]] - `references` [EXTRACTED]
- [[agrees_with_its_formula()]] - `references` [EXTRACTED]
- [[away_from()]] - `references` [EXTRACTED]
- [[bounds_2]] - `defines` [EXTRACTED]
- [[build()_1]] - `references` [EXTRACTED]
- [[build()]] - `references` [EXTRACTED]
- [[check()_3]] - `references` [EXTRACTED]
- [[check_identity()]] - `references` [EXTRACTED]
- [[closest_point()]] - `references` [EXTRACTED]
- [[compiled()]] - `references` [EXTRACTED]
- [[coverage()]] - `references` [EXTRACTED]
- [[design()]] - `references` [EXTRACTED]
- [[distance_to_true()]] - `references` [EXTRACTED]
- [[evaluate()_4]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `references` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[face_count()]] - `references` [EXTRACTED]
- [[face_sets]] - `defines` [EXTRACTED]
- [[field_range()]] - `references` [EXTRACTED]
- [[impl__1]] - `references` [EXTRACTED]
- [[instances_4]] - `defines` [EXTRACTED]
- [[leaf_eval()]] - `references` [EXTRACTED]
- [[leaf_range()]] - `references` [EXTRACTED]
- [[leaves]] - `defines` [EXTRACTED]
- [[make_edges()]] - `references` [EXTRACTED]
- [[make_formula()]] - `references` [EXTRACTED]
- [[make_reference_evaluator()]] - `references` [EXTRACTED]
- [[only_unions()]] - `references` [EXTRACTED]
- [[ops()]] - `references` [EXTRACTED]
- [[points_at()]] - `references` [EXTRACTED]
- [[probe()]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[ray_cast()]] - `references` [EXTRACTED]
- [[root_class]] - `defines` [EXTRACTED]
- [[run()_6]] - `references` [EXTRACTED]
- [[sample_leaf()]] - `references` [EXTRACTED]
- [[shared_ptr_38]] - `references` [EXTRACTED]
- [[slice()]] - `references` [EXTRACTED]
- [[tape]] - `defines` [EXTRACTED]
- [[vector_124]] - `references` [EXTRACTED]
- [[witness()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_90