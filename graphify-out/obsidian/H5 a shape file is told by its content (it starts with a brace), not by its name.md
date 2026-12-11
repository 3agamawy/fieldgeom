---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 138"
location: "L172"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_138
---

# H5: a shape file is told by its content (it starts with a brace), not by its name

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H4 | **The JSON reader is our own** (`core/json_value`), limited to 64 MiB and 64 levels of nesting | No dependency for a small, fixed job. The limits keep a hostile upload from exhausting memory or the stack | Cheap |

Open in VS Code: [docs/DECISIONS.md:187](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:187)
<!-- context:end -->

## Connections
- [[Engineload()]] - `rationale_for` [INFERRED]
- [[looks_like_shape()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_138