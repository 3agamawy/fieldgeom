---
source_file: "include/fieldgeom/process/frames.h"
type: "code"
community: "Community 362"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_362
---

# FramedField

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::process::FramedField` · in [[frames.h]] · [include/fieldgeom/process/frames.h:83](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/process/frames.h:83)

```cpp
// A field and the frame its coordinates are in.
struct FramedField {
  FrameId frame;
  std::shared_ptr<const compile::Program> program;
};
```
<!-- context:end -->

## Connections
- [[FrameId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Stockfield()]] - `references` [EXTRACTED]
- [[frame_8]] - `defines` [EXTRACTED]
- [[frames.h]] - `contains` [EXTRACTED]
- [[probe()_3]] - `references` [EXTRACTED]
- [[program_12]] - `defines` [EXTRACTED]
- [[shared_ptr_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_362