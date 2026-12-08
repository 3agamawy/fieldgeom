---
source_file: "docs/reports/FREEFORM.md"
type: "document"
community: "Community 286"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_286
---

# FREEFORM.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/FREEFORM.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FREEFORM.md) · 78 lines

Recent commits:

- 2026-12-08 · `4fe5492f3` · Report on freeform faces, and what is left without a side

### Full text

#### Freeform faces (item 3, P5)

Built on 2026-12-08, on the processor. Faces on B-spline surfaces, surfaces of revolution and
surfaces of linear extrusion now have a distance, a side and an error bound like every other face.
How it works: `ARCHITECTURE.md`, section 4.10.

##### The three marks

| Mark | Measured | Passed |
|---|---|---|
| No wrong answer against a slow brute-force check | 0 wrong in every check below, after one fix: see "Springs that run through themselves" | yes |
| Stated error at most 0.001 mm | at most 0.00035 mm on the 89 sound BenchCAD files with freeform faces, 20,000 points each | yes |
| Points where inside or outside cannot be told: from 10.5% to under 1% on the BenchCAD edit set | 5.0% (1,480,498 of 29,800,000) | **no** |

**Why the third mark is not met.** I set it on a wrong reading: I had put all the open points down
to freeform faces. (The 10.5% was also counted against the points compared. Against all points it
is 9.5%.) By cause:

| Cause | Files | Points before | Points now |
|---|---|---|---|
| Freeform faces, in sound solids | 89 | 1,362,830 | 6 |
| Solids that are not closed as written | 62 | 1,240,000 | 1,239,993 |
| Coil springs that run through themselves | 10 | 200,000 | 200,000 |
| An edge on a hyperbola that the edge code refuses | 2 | 40,000 | 40,000 |
| No freeform face, a few points each, not looked into | 35 | 499 | 499 |

On the files this work is about, 6 of 1,780,000 points are left, each on the surface within its
error bound. The rest needs decisions, not more freeform work: `OPEN_QUESTIONS.md`, A7 and A10.

##### The checks

- **Sheets against brute force:** 24,000 points on 60 freeform sheets. No answer is more than 1.5e-12
  mm farther than the best of a dense search, and every place found is on the sheet. At 5 points the
  dense search itself missed the nearest place. Widest answer: 4.99e-5 mm.
- **Blocks with a wavy top against brute force:** 48,000 points on 24 blocks, all right, no side
  open. Widest answer: 5e-5 mm.
- **Twins:** 16 test solids whose exact answers are known are written again with their faces as
  B-spline or swept surfaces, all of them or every second one. 20,000 points for each of these four
  versions. All right, no side open. Widest answer: 1.26e-4 mm.
- **A mesh as the judge:** the 89 sound BenchCAD files. For 87 of them a fine mesh was made with Open
  CASCADE, and its winding number says inside or outside, for every point farther from the surface
  than three times the mesh's own error. 586,617 points, 0 disagreements. Open CASCADE cannot mesh
  the dome of the other two, a rivet. They were checked with the rivet's own formula: 40,000 points,
  0 wrong, none open.
- **Open CASCADE's own test for inside**, at the points of 2026-12-06, 20,000 a file: 67 of the 89
  files have the same number of points inside. 20 differ by 1 to 29 points. In the two rivet files it
  finds no point inside at all. In these 22 files the judge above agrees with us.
- **All public files, the field at 4,000 points a file:** certified 95.2% on BenchCAD (91.6% before),
  100.0% on NIST (99.3%), 100.0% on SolidCraft (86.4%), 99.8% on STEPcode (50.0%). 0 disagreements
  with the count along rays, wherever rays can count.
- **Other public files with freeform faces:** NIST 12 files, 5 of 3,600 points
  without a side. SolidCraft 13 files and STEPcode 2 files, no fault of ours found. One SolidCraft
  file has a real gap of 4 to 5 mm, which Open CASCADE finds too.

In a file with gaps of its own the bound is wider: up to 0.15 mm in one NIST file, which is four
times the gap measured in that file (`DECISIONS.md`, E11).

##### Springs that run through themselves

The judge first found 137 wrong answers, in two files: coil springs whose wire is thicker than the
distance between their end coils, so that the turns overlap. Such a surface has no clear inside.
The sides next to the overlap were wrong, and they were called certain. Open CASCADE's test made the
same mistake. Solids with freeform faces are now searched for this when they are loaded. It finds ten
files, all coil springs, and gives them no side. In some of them the turns overlap by only about
0.003 mm. The search takes 0.07 s in the middle and 1.7 s at most. When it finds nothing, nothing is
proven. Solids without freeform faces are not searched yet (`OPEN_QUESTIONS.md`, A7).

##### Speed

20,000 points on one of those 89 files took 2.5 s in the middle, loading included, and 86 s at most
(a twist drill), with three files running at once on 8 of the 12 processor threads. Flat and round
faces are far faster. Near freeform faces the GPU asks the processor, so a simulation close to such
a face runs at this speed. The search on the GPU itself is not built.

##### What is refused, with a reason

Degrees above 16, weights that are not positive, hyperbolas and parabolas as the profile of a swept
surface, outlines that do not close, offset surfaces.
<!-- context:end -->

## Connections
- [[Freeform faces (item 3, P5)]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_286