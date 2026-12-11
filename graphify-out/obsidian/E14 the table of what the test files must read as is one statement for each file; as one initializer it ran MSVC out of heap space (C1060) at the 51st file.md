---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 23"
location: "L216"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_23
---

# E14: the table of what the test files must read as is one statement for each file; as one initializer it ran MSVC out of heap space (C1060) at the 51st file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | L8 | **Edits are eleven typed commands, applied all or none** (`graph/history.h`). The shape that results must pass the graph's own rules and the records' rules, or nothing is changed. Their JSON form comes with the service (P4), under the names already given | `ARCHITECTURE.md`, section 12.3. Nothing can leave a shape half edited | Cheap |

Open in VS Code: [docs/DECISIONS.md:216](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:216)
<!-- context:end -->

## Connections
- [[gen_step_fixtures.py]] - `rationale_for` [INFERRED]
- [[reader_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_23