---
source_file: "include/fieldgeom/io/importer.h"
type: "code"
community: "Real Files Tests"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Real_Files_Tests
---

# Part

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::io::Part` · in [[importer.h]] · [include/fieldgeom/io/importer.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/io/importer.h:35)

```cpp
struct Part {
  std::string name;   // the product's name. Empty when the file names none
  brep::Model model;  // millimetres, in the part's own frame
  Units units;
  double stated_tolerance = -1.0;  // millimetres. Negative: the file states none
  brep::ModelCheck check;          // topology and measured tolerance of each solid
  SourceRef source;                // the representation that holds the solids
};
```
<!-- context:end -->

## Connections
- [[ImportResult]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[ModelCheck]] - `references` [EXTRACTED]
- [[Named]] - `references` [EXTRACTED]
- [[Reader]] - `references` [EXTRACTED]
- [[SourceRef]] - `references` [EXTRACTED]
- [[Units]] - `references` [EXTRACTED]
- [[check]] - `defines` [EXTRACTED]
- [[expect_part()]] - `references` [EXTRACTED]
- [[importer.h]] - `contains` [EXTRACTED]
- [[model_2]] - `defines` [EXTRACTED]
- [[name_2]] - `defines` [EXTRACTED]
- [[source_1]] - `defines` [EXTRACTED]
- [[stated_tolerance]] - `defines` [EXTRACTED]
- [[string_1]] - `references` [EXTRACTED]
- [[units_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Real_Files_Tests