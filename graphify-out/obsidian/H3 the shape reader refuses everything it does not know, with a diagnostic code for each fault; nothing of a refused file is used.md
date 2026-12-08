---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 18"
location: "L170"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_18
---

# H3: the shape reader refuses everything it does not know, with a diagnostic code for each fault; nothing of a refused file is used

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | F15 | **The test on real files prints one line per folder under `samples/`, never a line per file** | U16: nothing about your own files may leave this computer, and a test log is easily copied | Cheap |

Open in VS Code: [docs/DECISIONS.md:170](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:170)
<!-- context:end -->

## Connections
- [[Reader_1]] - `rationale_for` [INFERRED]
- [[from_json()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_18