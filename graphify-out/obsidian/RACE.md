---
source_file: "docs/reports/RACE.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# RACE.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/RACE.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/RACE.md) · 57 lines

Recent commits:

- 2026-12-07 · `fa6715c34` · Race again with designs answered by their formulas
- 2026-12-07 · `a3f72ff5c` · Bench: fieldgeom against Open CASCADE and CadQuery

### Full text

#### fieldgeom against Open CASCADE and CadQuery

2026-12-07, i7-8700K (8 of 12 threads for every engine) and GTX 1080. Average seconds for each part,
over 8 designs. Shorter is better.

| Engine | Get the part ready | 10,000 distances | Both | Make the picture |
|---|---|---|---|---|
| Open CASCADE 7.9 | 0.101 | 3.32 | 3.42 | 0.011 |
| CadQuery 2.8 | 0.101 | 10.96 | 11.06 | 0.033 |
| fieldgeom, STEP, processor | 0.002 | 0.039 | 0.040 | 4.07 |
| fieldgeom, STEP, GPU | 0.047 | 0.001 | 0.048 | 0.79 |
| fieldgeom, design, processor | 0.072 | 0.093 | 0.165 | 6.43 |
| fieldgeom, design, GPU | 0.128 | 0.001 | 0.129 | 0.82 |

On 15 parts of BenchCAD, which are STEP files, getting ready and 10,000 distances took Open CASCADE
3.02 s, CadQuery 8.65 s, fieldgeom 0.054 s on the processor and 0.035 s on the GPU.

- **Distances are the strong side, pictures the weak one.** Open CASCADE lays triangles on the faces
  it knows. fieldgeom finds the surface by asking the field.
- **A design is slower to get ready than its STEP file.** Most of that is the table of faces
  (`DESIGNS.md`). But the STEP file is already built, and the other engines build the part.
- **Open CASCADE built 6 of the 8 designs faster** than fieldgeom made its table. The average is
  close because of one part with a rounded pocket.
- **Every answer agrees** with Open CASCADE within 0.001 mm.

##### Again, with designs answered by their formulas

Later on 2026-12-07, for fieldgeom only. The same 8 designs and points, average milliseconds on the
GPU. The old program was run again next to it, because getting ready had been measured too slow above
(a STEP file takes 25 ms and not 47). The numbers of Open CASCADE and CadQuery are those above.

| Engine | Get the part ready | Ready and 10,000 distances | Make the picture |
|---|---|---|---|
| Open CASCADE | 101 | 3,420 | 11 |
| CadQuery | 101 | 11,060 | 33 |
| fieldgeom, STEP | 25 | 27 | 839 |
| fieldgeom, design, old: table and bricks | 85 | 86 | 784 |
| fieldgeom, design, new: formula first | 0.7 | 74, all exact | 576 |
| fieldgeom, design, formula alone | 0.7 | 1.7, 98.8% exact | |

- **When every distance has to be exact, little is gained.** Six of the 8 designs have 9 to 587 points
  in 10,000 that the formula is not certain of, and the table is made for those. The formula alone
  gives their side and a safe bound.
- **The picture is drawn from the formula** where no shapes had to be joined up: 2.6 times as fast on
  average for 6 designs. The two with rounded pockets are drawn from the table as before. They take
  about 30% longer, because the table is now made for the picture and not when the file is opened.
- All 80,000 answers are certified, and agree with the old ones within 0.0006 mm.

##### How it was measured

Open CASCADE and CadQuery have no geometry on the GPU. Both were called from
Python, with the distances spread over 8 processes. Open CASCADE is a general kernel and is not made
for many single distances. Left out: 3 of 20 BenchCAD parts that fieldgeom cannot answer yet, 2 that
Open CASCADE was not run on, and 2 designs whose Open CASCADE run was short of memory. The numbers of
every part are in `race.json`. The programs are `bench/engine_race.cpp` and `tools/race.py`.

To compare another GPU with the GTX 1080: `speedtest/README.md`.
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[REFERENCES_1]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[fieldgeom against Open CASCADE and CadQuery]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84