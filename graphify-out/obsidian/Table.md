---
source_file: "include/fieldgeom/boundary/table.h"
type: "code"
community: "Community 69"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# Table

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::boundary::Table` · in [[table.h]] · [include/fieldgeom/boundary/table.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/boundary/table.h:25)

```cpp
struct Table {
  std::shared_ptr<const compile::Program> program;  // the design as one solid. Null: no table
  std::shared_ptr<const brep::Model> model;         // its faces, edges and corners
  std::shared_ptr<const brep::FaceSet> solid;       // the same, prepared for distances
  std::string why;                                  // why there is no table
  double seconds = 0.0;                             // what it took
};
```
<!-- context:end -->

## Connections
- [[dot-finish()_2]] - `references` [EXTRACTED]
- [[dot-run()_3]] - `references` [EXTRACTED]
- [[Case_2]] - `references` [EXTRACTED]
- [[FaceSet_24]] - `references` [EXTRACTED]
- [[Model_35]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[agrees_with_its_formula()]] - `references` [EXTRACTED]
- [[build()_1]] - `references` [EXTRACTED]
- [[model_36]] - `defines` [EXTRACTED]
- [[on_gpu()]] - `references` [EXTRACTED]
- [[points_around()]] - `references` [EXTRACTED]
- [[program_17]] - `defines` [EXTRACTED]
- [[seconds_7]] - `defines` [EXTRACTED]
- [[shared_ptr_55]] - `references` [EXTRACTED]
- [[solid_13]] - `defines` [EXTRACTED]
- [[string_136]] - `references` [EXTRACTED]
- [[table.h]] - `contains` [EXTRACTED]
- [[why_13]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69