---
source_file: "docs/specs/C3.md"
type: "document"
community: "Community 84"
location: "L54"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# Draft pass marks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[C3|docs/specs/C3.md]] › C3 specification: cut playback, 3-axis and 3+2
> **Draft pass marks**
>
> | Draft | What is measured | Pass |
> |---|---|---|
> | a | The G-code reader | Small programs written by hand give exactly the moves expected. A word outside G0 to G3 in absolute coordinates is refused with its line and its text. 0 words skipped |
> | b | Arcs | The swept field of an arc holds, in its enclosure, the least of an independent outline distance over many places along the arc |
> | c | States | The stock after move `i` of a program with arcs gives the bits of a stock built from the first `i` moves |
> | d | The deviation map | On a block with a pocket cut to a known depth: every certified deviation is within its bound of the known value. Certified, bound-only and unknown are counted apart |
> | e | Gouges | A planted gouge of known depth is flagged, with its move and the zone of the tool. A program without one has 0 flags. Flags without a bound that proves them: 0 |
> | f | Collisions | A shank that reaches the material, a holder that reaches the fixture, and a rapid move through material are each flagged with zone and move. A clear program has 0 flags |
> | g | 3+2 | The same program in a tilted work frame gives the answers of the setup that is not tilted, within the bounds the two state |
> | h | The click | At seeded points of the cut surface the move named is the nearest one, and the line of the program is its line |
> | i | Small cases against brute force | The remaining stock of small programs against a reference that takes many places along every move: 0 answers outside their bound |
> | j | The page | Its unit tests and its test in a browser pass: scrubbing, the map, the flags and the click |
>

Open in VS Code: [docs/specs/C3.md:54](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C3.md:54)
<!-- context:end -->

## Connections
- [[C3 specification cut playback, 3-axis and 3+2]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84