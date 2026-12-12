---
source_file: "docs/reports/P6.md"
type: "document"
community: "Community 420"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_420
---

# reports/P6.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/P6.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P6.md) · 137 lines

Recent commits:

- 2026-12-10 · `96a9aa885` · docs: the reports of P6 and of the viewer's marks (P4)

### Full text

#### P6 report: hardening on real files

Plan: `docs/plans/P6.md`. Run unattended on 2026-12-09 and 2026-12-10; nothing pushed.

- **Done:** items 1, 4, 5, 6 and 7, but for one mark of item 6: a probe inside a part of an assembly
  is as right as the part alone gives it, but not always the same bits.
- **Partly:** item 3. Building takes half the GPU memory it took. Building a part of space at a time
  was not done.
- **Stopped:** item 2. The public part meets the mark: 0.0526% of its points are left, 2% allowed.
- **Full suites:** after item 3, MSVC 493 of 493 and clang-cl 492 of 493 (a test that could fail by
  chance, since put right). After item 6, 504 of 504 with both. Only documents changed after that.
- **Not verified:** item 3 under the 10 GB cap (4 to 6 GB were free to use); an assembly of
  thousands of faces made by a CAD program (no public one was found, so one was put together from
  public parts); your own check of the viewer (`P4.md`).
- **Questions:** (1) item 3: build large parts a part of space at a time, or try with everything
  else closed first? (2) Should the engine answer touching parts on the GPU (item 7.2)? (3) May the
  fingerprint's equation of a part that folds onto itself pass through itself by 1e-6 mm?
- The marks on your own files: `samples/P6_PRIVATE.md`, on this computer only.

##### Item 1. The viewer shares its memory, and says how much it has

| Measured | Before | After |
|---|---|---|
| A freeform part (`t2med_twisted_drill_gt`) opened alone, time to the solid | 162.0 s, 26.0% of the points left to the processor | 2.7 s, 0.70% |
| Browser test, 11 MB allowed: a large test file, then a small one | | the GPU answers 72.4% of the points of the large one and 100% of the small one's; 5 MB taken, then 7.2 MB, and 2.3 MB after the large one was closed |
| Browser test, too little allowed | no reason | "not enough memory for its bricks, they would need at least 1.5 MB" |

##### Item 2. Freeform points left to the processor

Stopped; what the marks on the public parts ask for holds. Reasons on the public freeform parts, in
points left while the solid is drawn: helical gear 875 (side), torsion spring 832 (823 side, 9 a box
is near), bevel gear 658 (262 side, 287 trim, 109 box), cotter pin 1,127 (902 side, 224 box, 1
trim), worm screw 4,994 (3,009 side, 1,980 trim, 5 box), twisted drill 2,506 (1,875 side, 609 trim,
22 box), and rivet, frame, nut and pan head none.

##### Item 3. Large parts reach the GPU

The GPU's memory while building, at most, and the time that building takes, one run each:

| Part | Bricks | Before (`2bbc8dd9c`) | After |
|---|---|---|---|
| NIST ctc02 | 1,286 MB | 3,075 MiB, 0.828 s | 1,703 MiB, 0.909 s |
| Twisted drill | 923 MB | 2,917 MiB, 0.676 s | 1,451 MiB, 0.624 s |
| Worm screw | 817 MB | 2,412 MiB, 0.970 s | 1,175 MiB, 0.930 s |
| Bevel gear | 686 MB | 2,360 MiB, 0.991 s | 1,157 MiB, 1.013 s |
| Helical gear | 301 MB | 1,158 MiB, 0.284 s | 645 MiB, 0.285 s |

**Why ctc02 did not fit in between.** Runs of 2026-12-10 said "no graphics card: out of memory".
Neither the budget of item 1 (`fg_speed_check` has none) nor the freeform pieces caused it (the
commit before item 3 builds it). The first try at item 3 did: buffers that grow by an eighth
instead of a half. Near the end of a large build that holds the old and the new buffer at almost
full size. It came to more than the 5 GB that `gentle` allowed, which counts the GPU's memory too.
Now a large buffer grows where it is (decision G53) and the part needs less than before.

##### Item 4. The overlap check on every solid

| 1,595 public files, the middle of 3 runs | `freeform` | `all` |
|---|---|---|
| Loading them all | 91.9 s | 107.9 s |
| One file, median | 2 ms | 9 ms |
| One file, worst | 3.130 s | 3.085 s |
| The 1,452 files without freeform faces, median and worst | 1 ms, 0.228 s | 8 ms, 0.380 s |

The same 10 solids cross themselves either way, all of them coil springs whose coils overlap. The
largest increase is 0.307 s, on `nist_ftc_06_asme1_ap242-e2`.

##### Item 5. Every public file with today's engine

1,595 files, none failed to load. Three hold no solid: `nist_ftc_08_asme1_ap242-e1-tg` (triangles
only), `thread_crest_band` and `tiny_rounds_coarse_tolerance` (content that is not supported).

| | Now | Before |
|---|---|---|
| Side against the ray count | 3,442,897 points, 0 disagree | 3,429,061, 0 disagree |
| Distance outside its bound, against brute force (1,493 files) | reference 2,664,000 points, bricks 2,225,415: 0 | 100 files: 0 |

| Folder | Files | Points compared | Certified | Widest bound |
|---|---|---|---|---|
| BenchCAD | 1,493 | 3,229,574 | 99.9% | 0.0312 mm |
| SolidCraft | 58 | 118,220 | 100% | 23.2 mm (10.3 mm where the side is known) |
| NIST | 33 | 63,980 | 100% | 0.101 mm |
| STEPcode | 4 | 17,123 | 99.8% | |
| Demo and others | 7 | 14,000 | 100% | |

Three of the points differ from the brute force by up to 0.03 mm, and there the brute force is
wrong: its points lie just inside a round hole, beyond the edge of the face. Faces not evaluated: 6
in BenchCAD (an edge on a hyperbola, too far out) and 2 in SolidCraft (a curve that is not read).

Of the entity kinds that appear, 72 are read, 185 are ignored and 23 are not supported:
triangulated shapes, wireframe and surface models, open shells (14 files), composite curves (8),
polylines (7), geometric curve sets (22) and others. The most frequent diagnostics: `brep.gap` 67
files, `brep.shared_edge` 39, `step.unsupported_content` 35, `brep.loop_turned` 23,
`step.no_product_structure` 20, `face_set.crossing` 10.

##### Item 6. Larger assemblies

No public assembly of thousands of faces is among the samples, and a shape file cannot place a STEP
part. So a script wrote one STEP assembly of four public BenchCAD parts in five places, 6,391 faces
once placed, 1.26 by 0.87 m. Through the viewer's service:

| | Mark | Before | After |
|---|---|---|---|
| Load | | 0.75 s | 0.66 s |
| Outline | 2 s | 0.22 s | 0.21 s |
| Solid | 30 s | 2.50 s | 1.53 s |
| A cut of 442,400 points, after the solid | 2 s | 18.1 s | 1.62 s |
| The same before the solid, which makes the bricks | 2 s | 19.3 s | 2.84 s |
| 10,000 probes | | 1.52 s | 0.29 s |
| Probes with the bits of the part alone | all | 6,401 | 6,401 |

- The page draws the solid by itself, so a cut comes after it: mark met. Memory: 720 MB of 4,826
  allowed on the GPU, 1.3 GB for the program. Of the solid's points 0.14% go to the processor. Of
  the cut's 36% do: they lie outside the cubes of the parts, which are small and far apart.
- The time went into the reference, which asked all five parts at every point. Now it asks only
  those that can be the nearest (decision G56).
- Probes: 2,328 more values differ by up to 1e-12 mm, the rounding of the placement. 1,271, inside a
  part, differ by up to 0.00064 mm: there a union states a tighter range than a part alone (0.0019
  against 0.0026 mm each way). Both are within their bounds, and every point is certified.

##### Item 7. Loose ends

1. **F6: yes, for whole answers.** Parts without a freeform face had become 14 to 32% slower on the
   GPU, because the code for freeform faces sat in the same kernel. Compiled once with and once
   without it, whole answers are 4.5% slower at most. The kernel alone is 6 to 7% slower on 2 of 4
   parts (`specs/FREEFORM_GPU.md`).
2. **The test assembly's 7.9% of points outside its bricks: explained.** They are not outside. They
   are where parts touch, and there the GPU does not decide which face is the boundary. Of 866,714
   points 68,155 are left: 67,733 now say "not settled together" and 422 "no side".
3. **The bar:** without the GPU it stood still at most 1.8 s on three public parts.
4. `reports/P4.md` is written.

**A check that looked wrong.** On ctc02 `fg_speed_check` printed "largest difference 1.11e-02 mm"
beside "wrong 0". The answer was right and the check was not: the GPU said 0.041254 mm, and the
place the reference names is 0.041254 mm away. For a point within the file's gaps the check took off
the gaps of the whole file, where the reference had added only those nearby, and then allowed an
error as large as the distance. Put right, 40,000 points on ctc02 show 0 wrong and at most
0.000043 mm. The test of the bricks had the same fault and passes without it.
<!-- context:end -->

## Connections
- [[P6 report hardening on real files]] - `contains` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_420