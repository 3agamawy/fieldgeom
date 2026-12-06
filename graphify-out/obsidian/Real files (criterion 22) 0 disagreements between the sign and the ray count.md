---
source_file: "docs/reports/P2.md"
type: "concept"
community: "B-rep Topology Types"
location: "L53"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# Real files (criterion 22): 0 disagreements between the sign and the ray count

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`
> **Real files (criterion 22)**
>
> Per solid that is closed and bounded, 2,000 seeded points for the sign and, per file, 4,000 for the
> shares.
>
> | Folder | Files | Solids (with an answer, all faces exact) | Sign compared | Disagree | Certified | Bound-only | Unknown | Widest certified bound |
> |---|---|---|---|---|---|---|---|---|
> | nist | 33 | 32 (32, 11) | 44,956 | 0 | 71.8% | 0.0% | 28.2% | 0.0425 mm |
> | solidcraft | 58 | 63 (60, 38) | 82,991 | 0 | 67.5% | 1.6% | 30.9% | 1.19 mm |
> | stepcode-data | 4 | 10 (10, 2) | 5,176 | 0 | 50.0% | 2.7% | 47.3% | 1.37e-10 mm |
> | our own cube | 1 | 1 (1, 1) | 2,000 | 0 | 100.0% | 0.0% | 0.0% | 5.32e-13 mm |
>
> - **"Unknown" is the price of B-spline geometry before P5**: a point whose nearest face may be one
>   that is not evaluated yet has no certified answer. It is not an error.
> - **A wide certified bound comes from the file, not from the arithmetic.** The bound includes twice
>   the largest gap measured between pieces the file joins, so 0.0425 mm means a gap of about 0.02 mm
>   in a NIST file. The SolidCraft folder holds regression files that are built with gaps on purpose.
> - 91 rays in the NIST folder gave no answer and were not compared. 6 files have no field box (no
>   solid, or a solid that has no answer).
>
> **Two defects were found by this check and fixed, each with a test of its own.** At the quick tier
> the first run showed 61 disagreements in the SolidCraft folder and none elsewhere:
>
> 1. A cone whose side face runs to the tip with no vertex there was answered wrongly and certified
>    (60 of the 61, one public file). `DECISIONS.md`, F5.
> 2. In a file with a 0.3 mm step between two faces, a ray could slip through the step and report
>    the wrong side (the remaining 1). `DECISIONS.md`, F6. A limit that remains is in
>    `OPEN_QUESTIONS.md`, A6.
>

Open in VS Code: [docs/reports/P2.md:53](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:53)
<!-- context:end -->

## Connections
- [[P2 criterion 22 on real files the normal rule agrees with ray parity]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/B-rep_Topology_Types