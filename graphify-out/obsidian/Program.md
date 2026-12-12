---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 222"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_222
---

# Program

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::Program` · in [[program.h]] · [include/fieldgeom/compile/program.h:122](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:122)

```cpp
struct Program {
  std::vector<Leaf> leaves;
  std::vector<Instr> tape;  // postfix order: the last instruction is the root
  std::vector<std::shared_ptr<const brep::FaceSet>> face_sets;
  std::vector<std::shared_ptr<const sweep::Swept>> sweeps;  // by Leaf::resource of a Sweep leaf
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
- [[dot-Planted()]] - `references` [EXTRACTED]
- [[dot-Quick()]] - `references` [EXTRACTED]
- [[dot-Reference()]] - `references` [EXTRACTED]
- [[dot-create()_2]] - `references` [EXTRACTED]
- [[dot-draw()]] - `references` [EXTRACTED]
- [[dot-exact()_1]] - `references` [EXTRACTED]
- [[dot-field()_2]] - `references` [EXTRACTED]
- [[dot-forget()_1]] - `references` [EXTRACTED]
- [[dot-in_parts()]] - `references` [EXTRACTED]
- [[dot-make()]] - `references` [EXTRACTED]
- [[dot-root()]] - `references` [EXTRACTED]
- [[dot-simple()]] - `references` [EXTRACTED]
- [[Asked]] - `references` [EXTRACTED]
- [[Body]] - `references` [EXTRACTED]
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
- [[FramedField]] - `references` [EXTRACTED]
- [[Heavy]] - `references` [EXTRACTED]
- [[Held_1]] - `references` [EXTRACTED]
- [[InstanceInfo]] - `references` [EXTRACTED]
- [[Instr]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Loaded]] - `references` [EXTRACTED]
- [[Local]] - `references` [EXTRACTED]
- [[Lowering]] - `references` [EXTRACTED]
- [[Maker]] - `references` [EXTRACTED]
- [[Pair]] - `references` [EXTRACTED]
- [[Part_4]] - `references` [EXTRACTED]
- [[Part_6]] - `references` [EXTRACTED]
- [[Part_5]] - `references` [EXTRACTED]
- [[Part_7]] - `references` [EXTRACTED]
- [[RefPart]] - `references` [EXTRACTED]
- [[Reference]] - `references` [EXTRACTED]
- [[Scene]] - `references` [EXTRACTED]
- [[Stands]] - `references` [EXTRACTED]
- [[Swept_3]] - `references` [EXTRACTED]
- [[Table]] - `references` [EXTRACTED]
- [[Version_1]] - `references` [EXTRACTED]
- [[agrees_with_its_formula()]] - `references` [EXTRACTED]
- [[as_design()]] - `references` [EXTRACTED]
- [[away_from()]] - `references` [EXTRACTED]
- [[bounds_1]] - `defines` [EXTRACTED]
- [[build()]] - `references` [EXTRACTED]
- [[build()_1]] - `references` [EXTRACTED]
- [[by_the_field()]] - `references` [EXTRACTED]
- [[cameras()]] - `references` [EXTRACTED]
- [[cell_size()]] - `references` [EXTRACTED]
- [[check()_3]] - `references` [EXTRACTED]
- [[check_identity()]] - `references` [EXTRACTED]
- [[closest_point()]] - `references` [EXTRACTED]
- [[compiled()]] - `references` [EXTRACTED]
- [[coverage()]] - `references` [EXTRACTED]
- [[creases()]] - `references` [EXTRACTED]
- [[curvature()_2]] - `references` [EXTRACTED]
- [[descend()]] - `references` [EXTRACTED]
- [[design()]] - `references` [EXTRACTED]
- [[direct_view()]] - `references` [EXTRACTED]
- [[dirty_boxes()]] - `references` [EXTRACTED]
- [[distance_to_true()]] - `references` [EXTRACTED]
- [[evaluate()_4]] - `references` [EXTRACTED]
- [[evaluate_with()]] - `references` [EXTRACTED]
- [[export_mesh()]] - `references` [EXTRACTED]
- [[extract()]] - `references` [EXTRACTED]
- [[face_count()_1]] - `references` [EXTRACTED]
- [[face_geometry()]] - `references` [EXTRACTED]
- [[face_sets]] - `defines` [EXTRACTED]
- [[field_range()]] - `references` [EXTRACTED]
- [[foot()_3]] - `references` [EXTRACTED]
- [[has_spans()]] - `references` [EXTRACTED]
- [[highest_point()]] - `references` [EXTRACTED]
- [[hold()]] - `references` [EXTRACTED]
- [[impl__1]] - `references` [EXTRACTED]
- [[instances_1]] - `defines` [EXTRACTED]
- [[judged()]] - `references` [EXTRACTED]
- [[leaf_eval()]] - `references` [EXTRACTED]
- [[leaf_range()]] - `references` [EXTRACTED]
- [[leaves]] - `defines` [EXTRACTED]
- [[made()_1]] - `references` [EXTRACTED]
- [[make_edges()]] - `references` [EXTRACTED]
- [[make_formula()]] - `references` [EXTRACTED]
- [[make_reference_evaluator()]] - `references` [EXTRACTED]
- [[only_unions()]] - `references` [EXTRACTED]
- [[ops()]] - `references` [EXTRACTED]
- [[points_at()]] - `references` [EXTRACTED]
- [[possible()]] - `references` [EXTRACTED]
- [[prepare()]] - `references` [EXTRACTED]
- [[probe()]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[ray_cast()]] - `references` [EXTRACTED]
- [[refill()]] - `references` [EXTRACTED]
- [[refill()_1]] - `references` [EXTRACTED]
- [[root_class]] - `defines` [EXTRACTED]
- [[run()_6]] - `references` [EXTRACTED]
- [[same_piece()]] - `references` [EXTRACTED]
- [[sample_leaf()]] - `references` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[size_of()_1]] - `references` [EXTRACTED]
- [[slice()]] - `references` [EXTRACTED]
- [[surface_cells()]] - `references` [EXTRACTED]
- [[surface_of()_1]] - `references` [EXTRACTED]
- [[sweeps]] - `defines` [EXTRACTED]
- [[tape_1]] - `defines` [EXTRACTED]
- [[truth_of()]] - `references` [EXTRACTED]
- [[vector_66]] - `references` [EXTRACTED]
- [[witness()]] - `references` [EXTRACTED]
- [[witnesses()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_222