---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Assembly Representation Mapping"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Group

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::Group` · in [[reader_impl.h]] · [src/step/reader_impl.h:84](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:84)

```cpp
  // Representations that describe one shape: joined by relationships without a transformation,
  // or by being the shape of one product definition.
  struct Group {
    std::vector<std::uint32_t> reps;  // indices into reps_, in file order
    std::vector<Inst> products;       // the product definitions whose shape this is
    std::int32_t part = -1;
    std::int32_t component = -1;  // of its first product, or the one made for it
    bool usage_only = true;       // every representation in it only carries a usage's placement
  };
```
<!-- context:end -->

## Connections
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `contains` [EXTRACTED]
- [[component_3]] - `defines` [EXTRACTED]
- [[int32_t_1]] - `references` [EXTRACTED]
- [[part_3]] - `defines` [EXTRACTED]
- [[products]] - `defines` [EXTRACTED]
- [[reps]] - `defines` [EXTRACTED]
- [[uint32_t_11]] - `references` [EXTRACTED]
- [[usage_only]] - `defines` [EXTRACTED]
- [[vector_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Representation_Mapping