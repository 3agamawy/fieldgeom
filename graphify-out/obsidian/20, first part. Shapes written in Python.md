---
source_file: "docs/specs/STEPS_1_TO_7.md"
type: "document"
community: "Community 143"
location: "L119"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_143
---

# #20, first part. Shapes written in Python

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsSTEPS_1_TO_7|docs/specs/STEPS_1_TO_7.md]] › Steps #1 to #7 and the first part of #20: pass marks
> **#20, first part. Shapes written in Python**
>
> | # | Mark | Pass |
> |---|---|---|
> | 83 | The same file | Two example shapes written again as Python scripts (`python/examples`), and every other shape file of `tests/data` without feature records rebuilt node by node through the same functions, give the bytes of the files the engine writes for them. Feature records are not written from Python in this part |
> | 84 | Repeatable | The same script gives the same bytes on every run |
> | 85 | The engine reads it | A shape saved from Python loads in the engine, and its distances at seeded points are those of the hand-written file, bit for bit |
> | 86 | Parameters | A named parameter changed in the script changes the shape as its meaning says, measured through the engine |
> | 87 | Mistakes are said | A shape the format cannot hold (a wrong number of sizes, an input that is not a shape, a name used twice for a parameter) is refused in Python with a message, before a file is written |
>

Open in VS Code: [docs/specs/STEPS_1_TO_7.md:119](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/STEPS_1_TO_7.md:119)
<!-- context:end -->

## Connections
- [[Steps 1 to 7 and the first part of 20 pass marks]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_143