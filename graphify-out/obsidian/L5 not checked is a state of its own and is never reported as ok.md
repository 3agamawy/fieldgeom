---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 225"
location: "L187"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_225
---

# L5: "not checked" is a state of its own and is never reported as ok

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H4 | **The JSON reader is our own** (`core/json_value`), limited to 64 MiB and 64 levels of nesting | No dependency for a small, fixed job. The limits keep a hostile upload from exhausting memory or the stack | Cheap |

Open in VS Code: [docs/DECISIONS.md:187](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:187)
<!-- context:end -->

## Connections
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_225