---
source_file: "README.md"
type: "concept"
community: "Community 47"
location: "L163"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_47
---

# All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom › Step 2, done: files and shapes as fields
> - **Error bounds:** the largest on the test models is 1.87e-12 mm. A wider bound comes from a
>   file's own gaps, which are measured and added.
> - **Sign:** 0 disagreements with an independent ray count on 1,588 public STEP files (NIST,
>   STEPcode, SolidCraft and the BenchCAD edit set, none of them in this repository). Certified
>   points per folder: benchcad 95.2%, nist 100.0%, solidcraft 100.0%, stepcode-data 99.8%. Nearly all
>   of the rest belongs to files whose solids are not closed or run through themselves.
> - **Against Open CASCADE:** on the 745 before/after pairs of the BenchCAD edit set, 26,956,671
>   points were classified by both. They disagreed at 19. Each was checked by hand against the
>   part's own geometry, and each was an error of Open CASCADE's. Open CASCADE was used in a test
>   script only. It is not part of fieldgeom.
> - **Build:** 443 of 443 tests pass on MSVC and clang-cl, and both compilers give the same bits.

Open in VS Code: [README.md:163](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:163)
<!-- context:end -->

## Connections
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[Phase 2 cuts (only after Phase 1 is approved)]] - `references` [EXTRACTED]
- [[Phase 3 deeper engine]] - `references` [EXTRACTED]
- [[Phase 4 the CADCAM product, built last]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_47