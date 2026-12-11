---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L185"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L3: the state of a feature is never stored; it is worked out from the field after every edit, with what failed, where, and what to do

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Imported solids, scene, queries and slices, as built in step 2a
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | F15 | **The test on real files prints one line per folder under `samples/`, never a line per file** | U16: nothing about your own files may leave this computer, and a test log is easily copied | Cheap |

Open in VS Code: [docs/DECISIONS.md:185](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:185)
<!-- context:end -->

## Connections
- [[Every feature has a status after every edit ok, changed, broken, not checked, waiting or missing]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31