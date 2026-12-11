---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Community 8"
location: "L165"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_8
---

# .spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::spline` · in [[reader_impl.h]] · [src/step/reader_impl.h:165](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:165)

```cpp
  // The data of a B-spline curve: an index into model.splines, or brep::kNoIndex after
  // reporting why they cannot be used.
  std::uint32_t spline(Inst curve);
```
<!-- context:end -->

## Connections
- [[Reader]] - `method` [EXTRACTED]
- [[Readercurve_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_8