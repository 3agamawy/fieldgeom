---
source_file: "src/mesh/faces.h"
type: "code"
community: "Community 169"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_169
---

# faces.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/mesh/faces.h](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.h) · 14 lines

Recent commits:

- 2026-12-08 · `a2c00703d` · mesh: cut triangles where one face runs smoothly into the next

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (14 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #pragma once
>
> #include "fieldgeom/core/job.h"
> #include "fieldgeom/eval/evaluator.h"
> #include "fieldgeom/mesh/surface.h"
>
> namespace fg::mesh {
>
> // Cuts the triangles where the nearest face changes without a crease. Cancelled, it changes
> // nothing.
> void cut_at_faces(Surface& surface, const eval::Evaluator& evaluator, JobContext& job);
>
> }  // namespace fg::mesh
> ```
<!-- context:end -->

## Connections
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[faces.cpp]] - `imports` [EXTRACTED]
- [[job.h]] - `imports` [EXTRACTED]
- [[surface.cpp]] - `imports` [EXTRACTED]
- [[surface.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_169