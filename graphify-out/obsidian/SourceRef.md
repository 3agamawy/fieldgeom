---
source_file: "include/fieldgeom/core/diagnostic.h"
type: "code"
community: "Community 84"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_84
---

# SourceRef

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::SourceRef` · in [[diagnostic.h]] · [include/fieldgeom/core/diagnostic.h:22](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/diagnostic.h:22)

```cpp
// Where a piece of imported data came from. The type name points into static storage (a name
// from the importer's own table), so copies are cheap and never dangle.
struct SourceRef {
  std::uint64_t entity_id = 0;   // "#1234" in a STEP file. 0: not tied to one instance
  std::string_view entity_type;  // "ADVANCED_FACE"
};
```
<!-- context:end -->

## Connections
- [[Component]] - `references` [EXTRACTED]
- [[Curve_1]] - `references` [EXTRACTED]
- [[Diagnosticsadd()]] - `references` [EXTRACTED]
- [[Diagnosticsadd_once()]] - `references` [EXTRACTED]
- [[Edge_1]] - `references` [EXTRACTED]
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - `implements` [INFERRED]
- [[Face]] - `references` [EXTRACTED]
- [[Occurrence]] - `references` [EXTRACTED]
- [[Part]] - `references` [EXTRACTED]
- [[Readersrc()]] - `references` [EXTRACTED]
- [[Shell]] - `references` [EXTRACTED]
- [[Solid]] - `references` [EXTRACTED]
- [[Surface]] - `references` [EXTRACTED]
- [[Vertex]] - `references` [EXTRACTED]
- [[diagnostic.h]] - `contains` [EXTRACTED]
- [[entity_id_1]] - `defines` [EXTRACTED]
- [[entity_type_1]] - `defines` [EXTRACTED]
- [[ref()]] - `references` [EXTRACTED]
- [[ref()_1]] - `references` [EXTRACTED]
- [[source()]] - `references` [EXTRACTED]
- [[string_view_33]] - `references` [EXTRACTED]
- [[uint64_t_24]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_84