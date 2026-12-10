---
source_file: "docs/reports/FREEFORM.md"
type: "document"
community: "Community 272"
location: "L7"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_272
---

# The three marks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[FREEFORM_2|docs/reports/FREEFORM.md]] › Freeform faces (item 3, P5)
> **The three marks**
>
> | Mark | Measured | Passed |
> |---|---|---|
> | No wrong answer against a slow brute-force check | 0 wrong in every check below, after two fixes: see "Springs that run through themselves" and "The top of a dome" | yes |
> | Stated error at most 0.001 mm | at most 0.00035 mm on the 89 sound BenchCAD files with freeform faces, 20,000 points each | yes |
> | Points where inside or outside cannot be told: from 10.5% to under 1% on the BenchCAD edit set | 5.0% at first. 0.20% (6,023 of 2,986,000) after the work under "Later the same day" | yes |
>
> **Why the third mark was not met at first.** I set it on a wrong reading: I had put all the open points down
> to freeform faces. (The 10.5% was also counted against the points compared. Against all points it
> is 9.5%.) By cause:
>
> | Cause | Files | Points before | Points now |
> |---|---|---|---|
> | Freeform faces, in sound solids | 89 | 1,362,830 | 6 |
> | Solids that are not closed as written | 62 | 1,240,000 | 1,239,993 |
> | Coil springs that run through themselves | 10 | 200,000 | 200,000 |
> | An edge on a hyperbola that the edge code refuses | 2 | 40,000 | 40,000 |
> | No freeform face, a few points each, not looked into | 35 | 499 | 499 |
>
> On the files this work is about, 6 of 1,780,000 points are left, each on the surface within its
> error bound. The rest needed decisions, not more freeform work: `OPEN_QUESTIONS.md`, A7 and A10.
>

Open in VS Code: [docs/reports/FREEFORM.md:7](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/FREEFORM.md:7)
<!-- context:end -->

## Connections
- [[Freeform faces (item 3, P5)]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_272