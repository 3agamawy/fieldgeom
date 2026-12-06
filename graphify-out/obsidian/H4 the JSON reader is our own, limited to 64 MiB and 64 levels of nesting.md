---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "STEP Attribute Names"
location: "L168"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/STEP_Attribute_Names
---

# H4: the JSON reader is our own, limited to 64 MiB and 64 levels of nesting

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H4 | **The JSON reader is our own** (`core/json_value`), limited to 64 MiB and 64 levels of nesting | No dependency for a small, fixed job. The limits keep a hostile upload from exhausting memory or the stack | Cheap |

Open in VS Code: [docs/DECISIONS.md:168](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:168)
<!-- context:end -->

## Connections
- [[parse_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/STEP_Attribute_Names