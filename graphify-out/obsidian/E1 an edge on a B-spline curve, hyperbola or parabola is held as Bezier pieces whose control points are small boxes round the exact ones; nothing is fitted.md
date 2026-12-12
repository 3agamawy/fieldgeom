---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 356"
location: "L203"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_356
---

# E1: an edge on a B-spline curve, hyperbola or parabola is held as Bezier pieces whose control points are small boxes round the exact ones; nothing is fitted

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | H3 | **The reader refuses everything it does not know**: an unknown member, kind, version or unit, a missing or wrongly typed member, a name used twice, an id that points at nothing. Each has its own diagnostic code (`shape.*`), all faults that can be named are reported together, and nothing of a refused file is used | Never fail silently. A file from a later version must not be read as somethin …

Open in VS Code: [docs/DECISIONS.md:203](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:203)
<!-- context:end -->

## Connections
- [[Part 2d edges that are B-spline curves, hyperbolas or parabolas; a face with such an edge is evaluated like any other; B-spline surfaces and swept surfaces wait for P5]] - `references` [EXTRACTED]
- [[bezier.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_356