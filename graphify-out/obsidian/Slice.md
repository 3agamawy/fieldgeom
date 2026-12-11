---
source_file: "apps/fg/view.h"
type: "code"
community: "Community 229"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_229
---

# Slice

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::cli::Slice` · in [[view.h]] · [apps/fg/view.h:41](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view.h:41)

```cpp
// One planar cut through the field of the model.
struct Slice {
  char axis = 'x';                    // the model axis the plane is at right angles to
  double at = 0.0;                    // where it cuts that axis, mm
  query::SliceRequest request;        // the plane and its points
  std::vector<eval::Sample> samples;  // one per point, row by row. Empty until evaluated
};
```
<!-- context:end -->

## Connections
- [[Sample_19]] - `references` [EXTRACTED]
- [[SliceRequest_3]] - `references` [EXTRACTED]
- [[Slices]] - `references` [EXTRACTED]
- [[at_18]] - `defines` [EXTRACTED]
- [[axis_2]] - `defines` [EXTRACTED]
- [[request_1]] - `defines` [EXTRACTED]
- [[samples_1]] - `defines` [EXTRACTED]
- [[vector_102]] - `references` [EXTRACTED]
- [[view.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_229