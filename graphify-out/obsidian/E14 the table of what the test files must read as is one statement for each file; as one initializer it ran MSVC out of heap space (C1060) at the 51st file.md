---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 317"
location: "L216"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_317
---

# E14: the table of what the test files must read as is one statement for each file; as one initializer it ran MSVC out of heap space (C1060) at the 51st file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | L1 | **Features, face names and datums are records beside the graph** (`fg::graph`, `graph/feature.h`) **and are stored in the shape file** (members `datums` and `features`). The file version stays 1: a file without them reads as before | One model and one file. The records add no evaluation code, so no result of the field can change because of them | Medium: files will hold them |

Open in VS Code: [docs/DECISIONS.md:216](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:216)
<!-- context:end -->

## Connections
- [[gen_step_fixtures.py]] - `rationale_for` [INFERRED]
- [[reader_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_317