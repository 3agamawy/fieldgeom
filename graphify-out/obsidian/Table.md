---
source_file: "include/fieldgeom/boundary/table.h"
type: "code"
community: "Community 299"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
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
- [[FaceSet_12]] - `references` [EXTRACTED]
- [[Model_31]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[agrees_with_its_formula()]] - `references` [EXTRACTED]
- [[build()_1]] - `references` [EXTRACTED]
- [[model_21]] - `defines` [EXTRACTED]
- [[on_gpu()]] - `references` [EXTRACTED]
- [[points_around()]] - `references` [EXTRACTED]
- [[program_5]] - `defines` [EXTRACTED]
- [[seconds_2]] - `defines` [EXTRACTED]
- [[shared_ptr_22]] - `references` [EXTRACTED]
- [[solid_9]] - `defines` [EXTRACTED]
- [[string_77]] - `references` [EXTRACTED]
- [[table.h]] - `contains` [EXTRACTED]
- [[why_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299