---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Edge Tessellation"
location: "L193"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Edge_Tessellation
---

# L13: fg features lists features, states, datums, unrecognised surfaces and reference counts; --set name=value tries an edit without writing the file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L13 | **`fg features` lists features, states, datums, unrecognised surfaces and reference counts. `--set name=value` on `features` and `probe` changes a parameter by a command before the field is built, and never writes the file.** Exit code 2 when a feature is changed, broken or missing | The edit path can be tried by hand without a UI | Cheap |

Open in VS Code: [docs/DECISIONS.md:193](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:193)
<!-- context:end -->

## Connections
- [[features.cpp]] - `rationale_for` [INFERRED]
- [[fgmodel.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Edge_Tessellation