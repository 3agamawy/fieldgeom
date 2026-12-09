---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 110"
location: "L171"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_110
---

# H4: the JSON reader is our own, limited to 64 MiB and 64 levels of nesting

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F18 | **The view page draws a distance only between four certified samples. Elsewhere the slice is chequered, the legend counts those samples, and the read-out under the pointer calls the number a guess.** The colour scale is set by certified values alone | You saw it on your own parts on 2026-12-06: where the engine's status was "unknown", the page painted the engine's guess in the colours of a …

Open in VS Code: [docs/DECISIONS.md:171](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:171)
<!-- context:end -->

## Connections
- [[parse_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_110