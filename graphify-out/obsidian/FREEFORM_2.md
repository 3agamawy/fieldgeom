---
source_file: "docs/reports/FREEFORM.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# FREEFORM.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/FREEFORM.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FREEFORM.md) · 117 lines

Recent commits:

- 2026-12-08 · `be38a35c5` · Notes and report: 61 refused files are read, overlapping coils are one body
- 2026-12-08 · `4fe5492f3` · Report on freeform faces, and what is left without a side

### Full text

#### Freeform faces (item 3, P5)

Built on 2026-12-08, on the processor. Faces on B-spline surfaces, surfaces of revolution and
surfaces of linear extrusion now have a distance, a side and an error bound like every other face.
How it works: `ARCHITECTURE.md`, section 4.10.

##### The three marks

| Mark | Measured | Passed |
|---|---|---|
| No wrong answer against a slow brute-force check | 0 wrong in every check below, after two fixes: see "Springs that run through themselves" and "The top of a dome" | yes |
| Stated error at most 0.001 mm | at most 0.00035 mm on the 89 sound BenchCAD files with freeform faces, 20,000 points each | yes |
| Points where inside or outside cannot be told: from 10.5% to under 1% on the BenchCAD edit set | 5.0% at first. 0.20% (6,023 of 2,986,000) after the work under "Later the same day" | yes |

**Why the third mark was not met at first.** I set it on a wrong reading: I had put all the open points down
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
error bound. The rest needed decisions, not more freeform work: `OPEN_QUESTIONS.md`, A7 and A10.

##### Later the same day

You decided both, and they are built (`DECISIONS.md`, G44 to G48). All 1,493 files of the set were
run before and after, 2,000 points each:

| Files | Before | Now |
|---|---|---|
| 61 that were refused as not closed | no side at any point | a side at every point |
| 10 coil springs that run through themselves | no side at any point | a side at every point |
| 1 coil spring that Open CASCADE calls invalid too | no side | no side |
| 2 with an edge on a hyperbola that the edge code refuses | no side | no side |
| 1,419 others | | the same in every digit |

The judge is the winding number of a fine mesh made with Open CASCADE, at 20,000 points a file, for
every point farther from the surface than three times the mesh's own error:

| Files | Points judged | Wrong | Widest certified bound |
|---|---|---|---|
| the 61 | 1,208,085 | 0 | 0.00008 mm (at 122,000 points) |
| the 10 coils | 198,550 | 0 | 0.00071 mm |

For the coils the winding number was counted as signed crossings along three directions that had to
agree. At 3,000 points it was also worked out from solid angles, with the same result.

The test on all 1,588 public files, the field at 4,000 points a file: certified 99.9% on BenchCAD
(95.2% before). 0 disagreements with the count along rays at 3,429,061 points, wherever rays can
count.

Inside an overlap the distance is "at least this deep", and the status says bound-only: 169 of the
200,000 points. Solids that overlap like this are answered by the processor, never by the GPU.

##### The top of a dome

One of the 61 files, a rivet, showed a fault of this report's first version. Where a turned surface
meets its axis it shrinks to a point, and its normal there is rounding noise. The side came from
that noise. A test with such a dome got "outside, certain" for a point on the axis inside it.
A normal now counts only where it is clearly larger than rounding. In the test, 12,000 points around
the axis of 8 domes are all right.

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
files, all coil springs. They got no side at first, and are one body now. In some of them the turns overlap by only about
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
- [[README]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84