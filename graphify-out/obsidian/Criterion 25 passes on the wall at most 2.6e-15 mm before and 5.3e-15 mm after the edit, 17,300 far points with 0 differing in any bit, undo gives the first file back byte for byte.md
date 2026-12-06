---
source_file: "docs/reports/P2.md"
type: "concept"
community: "Community 123"
location: "L210"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_123
---

# Criterion 25 passes: on the wall at most 2.6e-15 mm before and 5.3e-15 mm after the edit, 17,300 far points with 0 differing in any bit, undo gives the first file back byte for byte

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsP2|docs/reports/P2.md]] › Part 2c: the feature layer › Pass criteria
> **Criterion 25.** A 40 x 30 x 12 block minus a 10 mm hole, declared as the hole "H1". At 360 points
> on the wall the distance is at most 2.6e-15 mm, inside the bound of each answer (the 20 points on
> the x and y axes are exactly on the wall and are held to the bound alone; the others are placed
> with a sine and a cosine and are allowed 2e-15 mm more for that), and each answer leads to H1 and
> its face "wall". On
> the axis the distance is exactly 5. After the command that sets the diameter to 20, the wall is at
> radius 10 (at most 5.3e-15 mm off), the feature and its face names are unchanged, the state is ok,
> and the old wall is 5 mm from the surface. Of 20,000 seeded points, 17,300 are far from the hole
> (decided from the sizes, not from the answers), and none of them differs in any bit between the
> two versions. Undo gives the first file back byte for byte, and redo the second.

Open in VS Code: [docs/reports/P2.md:210](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md:210)
<!-- context:end -->

## Connections
- [[P2 criterion 25, the hole test a 40 x 30 x 12 block minus a 10 mm through hole; the feature layer survives an edit]] - `references` [EXTRACTED]
- [[Part 2c the feature layer; 335 of 335 tests pass on both compilers at the quick tier]] - `references` [EXTRACTED]
- [[feature_test.cpp]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_123