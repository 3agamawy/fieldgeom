---
source_file: "README.md"
type: "concept"
community: "Community 5"
location: "L110"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_5
---

# Where the imported solid goes next: the face-set leaf and its BVH (not built yet)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Where fieldgeom sits › What is new: four points
> - *Implemented & Measured:* the face named is the nearest one at between 2,480 and 100,000 points
>   per test model, and 37,391 occurrences are right in each assembly file (step 2, criterion 12,
>   [[reportsP2|report]]). Features name their faces by role, and a name survives the feature
>   being rebuilt. The `Face ID` is one provenance record of 64 bits,
>   `(surface_role, op_id, parent_a, parent_b)`: 100,000 seeded records come back with the same
>   bits, and the processor and the GPU name the same record at 46,000 points (#1, [[reportsSTEPS_1_TO_7|report]]).
> - *Implemented & Measured, Phase 2, first milestone:* a surface that a tool cut names the move
>   that cut it and the zone of the tool, in the same 64 bits. At 400 of 400 points under a cut
>   surface the record names the nearest pass, and a shank that reaches the material is named as
>   the shank ([[reportsPHASE_2_M1|report]]).
> - *Planned / Roadmap (Modelled, not yet measured):* the roles that the record holds back and does
>   not give out yet: the blends of M7, and of the zones of a tool assembly `NON_CENTER_CORE`,
>   `NECK_RELIEF` and `HOLDER_TAPER`. Matching faces between two exports of one part is not built.

Open in VS Code: [README.md:110](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:110)
<!-- context:end -->

## Connections
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[imgbvh.png]] - `references` [EXTRACTED]
- [[imgface-set.png]] - `references` [EXTRACTED]
- [[interactivesw03-face-set.html]] - `references` [EXTRACTED]
- [[interactivesw04-bvh.html]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_5