---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 5"
location: "L129"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_5
---

# Node kinds: primitives, Profile2D, Revolve, FaceSet, Transform, Scale, Booleans, Offset, Sweep

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 2. Layers and modules
> - A module may use only the modules named in its "Depends on" cell, and what those depend on.
> - `graph` is pure data and knows nothing about how leaves are evaluated.
> - `step` knows nothing about fields and `brep` knows nothing about STEP. The reader produces neutral
>   B-rep data. A second CAD format later is a second importer, not a change to the kernel.
> - Clients contain no geometry code. Anything a client needs computed, it asks the engine for. That
>   is what keeps every UI, including the Phase 1 viewer, replaceable.
> - The field is geometry alone (step #6). No kernel or import module includes `process` or
>   `motion`, and none holds one of their terms: a feed, a spindle speed, a velocity, an
>   acceleration, a jerk. The build check refuses both, and a test plants each fault and sees it
>   refused (`tools/check_layering.cmake`). The shape of a tool and the places it takes are geometry
>   and stay in the kernel (`sweep`, `brep/brick_score.h`). What the machine does in time is not.
>   An answer holds a distance, its bound, a direction, a status and a provenance record, and the
>   record is never read back by an evaluator: two designs that differ only in their ids give the
>   same numbers bit for bit (`tests/field_apart_test.cpp`).
> - Nothing of second order runs through the tree on the GPU (step #10). A curvature is asked of
>   the one face that wins at a point, on the processor. The build check refuses a Hessian, a
>   second derivative or a curvature in the GPU's code, and a curvature header outside `query`,
>   `mesh`, `dfm` and `api` (`tools/check_layering.cmake`).

Open in VS Code: [docs/ARCHITECTURE.md:129](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:129)
<!-- context:end -->

## Connections
- [[Field graph (section 3) nodes, parameters and ids]] - `references` [EXTRACTED]
- [[Field graph nodes primitives, transforms, Booleans, offsets, revolved profile, imported B-rep face sets]] - `references` [INFERRED]
- [[In a field a Boolean is one more max() and an edit changes one number; there is no topology to rebuild]] - `conceptually_related_to` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_5