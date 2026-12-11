---
source_file: "docs/reports/FREEFORM.md"
type: "document"
community: "Community 312"
location: "L69"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_312
---

# The checks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FREEFORM_2|docs/reports/FREEFORM.md]] › Freeform faces (item 3, P5)
> **The checks**
>
> - **Sheets against brute force:** 24,000 points on 60 freeform sheets. No answer is more than 1.5e-12
>   mm farther than the best of a dense search, and every place found is on the sheet. At 5 points the
>   dense search itself missed the nearest place. Widest answer: 4.99e-5 mm.
> - **Blocks with a wavy top against brute force:** 48,000 points on 24 blocks, all right, no side
>   open. Widest answer: 5e-5 mm.
> - **Twins:** 16 test solids whose exact answers are known are written again with their faces as
>   B-spline or swept surfaces, all of them or every second one. 20,000 points for each of these four
>   versions. All right, no side open. Widest answer: 1.26e-4 mm.
> - **A mesh as the judge:** the 89 sound BenchCAD files. For 87 of them a fine mesh was made with Open
>   CASCADE, and its winding number says inside or outside, for every point farther from the surface
>   than three times the mesh's own error. 586,617 points, 0 disagreements. Open CASCADE cannot mesh
>   the dome of the other two, a rivet. They were checked with the rivet's own formula: 40,000 points,
>   0 wrong, none open.
> - **Open CASCADE's own test for inside**, at the points of 2026-12-06, 20,000 a file: 67 of the 89
>   files have the same number of points inside. 20 differ by 1 to 29 points. In the two rivet files it
>   finds no point inside at all. In these 22 files the judge above agrees with us.
> - **All public files, the field at 4,000 points a file:** certified 95.2% on BenchCAD (91.6% before),
>   100.0% on NIST (99.3%), 100.0% on SolidCraft (86.4%), 99.8% on STEPcode (50.0%). 0 disagreements
>   with the count along rays, wherever rays can count.
> - **Other public files with freeform faces:** NIST 12 files, 5 of 3,600 points
>   without a side. SolidCraft 13 files and STEPcode 2 files, no fault of ours found. One SolidCraft
>   file has a real gap of 4 to 5 mm, which Open CASCADE finds too.
>
> In a file with gaps of its own the bound is wider: up to 0.15 mm in one NIST file, which is four
> times the gap measured in that file (`DECISIONS.md`, E11).
>

Open in VS Code: [docs/reports/FREEFORM.md:69](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FREEFORM.md:69)
<!-- context:end -->

## Connections
- [[Freeform faces (item 3, P5)]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_312