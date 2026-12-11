---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 35"
location: "L173"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_35
---

# H6: ids are never given out twice, across a save and a load (next_ids)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F15 | **The test on real files prints one line per folder under `samples/`, never a line per file** | U16: nothing about your own files may leave this computer, and a test log is easily copied | Cheap |

Open in VS Code: [docs/DECISIONS.md:173](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:173)
<!-- context:end -->

## Connections
- [[Graphrestore()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_35