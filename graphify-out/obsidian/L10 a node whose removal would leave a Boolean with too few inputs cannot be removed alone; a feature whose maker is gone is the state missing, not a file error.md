---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 102"
location: "L192"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_102
---

# L10: a node whose removal would leave a Boolean with too few inputs cannot be removed alone; a feature whose maker is gone is the state "missing", not a file error

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F15 | **The test on real files prints one line per folder under `samples/`, never a line per file** | U16: nothing about your own files may leave this computer, and a test log is easily copied | Cheap |

Open in VS Code: [docs/DECISIONS.md:192](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:192)
<!-- context:end -->

## Connections
- [[history.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_102