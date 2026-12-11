---
source_file: "docs/reports/STEPS_1_TO_7.md"
type: "document"
community: "Community 143"
location: "L173"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_143
---

# #20, first part. Shapes written in Python: built on 2026-12-10

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[reportsSTEPS_1_TO_7|docs/reports/STEPS_1_TO_7.md]] › Steps #1 to #7 and the first part of #20: results
> **#20, first part. Shapes written in Python: built on 2026-12-10**
>
> **Implemented & Measured.** `python/fieldgeom/shapes.py`: a `Design` with the seven basic shapes
> (plane, sphere, box, cylinder, capsule, cone, torus), `move`, `turn`, `place`, `scale` and
> `offset`, `union`, `intersection`, `difference` and `complement` (also as `|`, `&`, `-` and `~`), named
> parameters, and `save`. It writes the file itself, in plain Python, and needs neither the engine
> nor numpy. The test is `python/test_shapes.py` (ctest `python.shapes`).
>
> | # | Mark | Result |
> |---|---|---|
> | 83 | The same file | **pass.** Two example scripts (`python/examples`) give the bytes of the stored files. 17 files of `tests/data` rebuilt node by node through the same functions give the same bytes. 3 files with feature records are left out, as the mark says |
> | 84 | Repeatable | **pass.** One script run 3 times in new processes, each with another hash seed: the same bytes |
> | 85 | The engine reads it | **pass.** 12,000 points, each asked twice: the distances, bounds and faces of the file from Python are those of the hand-written file, bit for bit |
> | 86 | Parameters | **pass.** A hole of 10 mm and of 12.5 mm: the wall is 5 and 6.25 mm from the axis. The parameter changed by name in the engine gives, at 2,000 points, the distances of the file written anew, bit for bit. A rod along z turned a quarter about x lies along y: three distances are right within their bounds |
> | 87 | Mistakes are said | **pass.** 20 mistakes, each refused in Python with a message, and no file written: a wrong number of sizes, an input that is no shape, a parameter name used twice, arithmetic on a parameter, a size that is no number among them |
>
> Each of 24 texts written from Python is valid against the schema of step #5.
>
> **Where the format lives.** The Python module writes the file itself, so the format is written in
> two places: the engine's writer and this module. What keeps them one format is the test: the same
> bytes for 17 files, and the published schema for every text (`DECISIONS.md`, G64).
>
> **Not in this part.** Features, datums, imported solids, profiles and revolves: the rest of step
> #20, in Phase 3.
>

Open in VS Code: [docs/reports/STEPS_1_TO_7.md:173](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEPS_1_TO_7.md:173)
<!-- context:end -->

## Connections
- [[Steps 1 to 7 and the first part of 20 results]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_143