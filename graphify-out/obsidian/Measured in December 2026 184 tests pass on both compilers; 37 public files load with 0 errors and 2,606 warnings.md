---
source_file: "README.md"
type: "concept"
community: "Community 280"
location: "L103"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_280
---

# Measured in December 2026: 184 tests pass on both compilers; 37 public files load with 0 errors and 2,606 warnings

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Where fieldgeom sits › What is new: four points
> - *Implemented & Measured:* the face named is the nearest one at between 2,480 and 100,000 points
>   per test model, and 37,391 occurrences are right in each assembly file (step 2, criterion 12,
>   [[reportsP2|report]]). Features name their faces by role, and a name survives the feature
>   being rebuilt. The `Face ID` is one provenance record of 64 bits,
>   `(surface_role, op_id, parent_a, parent_b)`: 100,000 seeded records come back with the same
>   bits, and the processor and the GPU name the same record at 46,000 points (#1, [[reportsSTEPS_1_TO_7|report]]).
> - *Planned / Roadmap (Modelled, not yet measured):* the roles that the record holds back and does
>   not give out yet: the swept cuts of Phase 2, the zones of a tool assembly (`CUTTING_FLUTE`,
>   `NON_CENTER_CORE`, `NECK_RELIEF`, `SHANK`, `HOLDER_TAPER`) and the blends of M7. Matching faces
>   between two exports of one part is not built.

Open in VS Code: [README.md:103](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:103)
<!-- context:end -->

## Connections
- [[P1 pass criteria results all twelve pass (184 of 184 tests on each compiler)]] - `references` [EXTRACTED]
- [[The public files (33 NIST, 4 STEPcode) 42 solids, all closed; 7,987 faces; 19,265 edges; every edge drawn]] - `semantically_similar_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_280