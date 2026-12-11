---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 213"
location: "L185"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_213
---

# L3: the state of a feature is never stored; it is worked out from the field after every edit, with what failed, where, and what to do

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H9 | **A shape file that cannot be read loads as a scene without a field**, as a damaged STEP file does. `fg probe` then ends with code 2, and `fg view` calls it failed and writes no page | One rule for every kind of file: the load succeeds and the diagnostics say what is wrong | Cheap |

Open in VS Code: [docs/DECISIONS.md:185](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:185)
<!-- context:end -->

## Connections
- [[Every feature has a status after every edit ok, changed, broken, not checked, waiting or missing]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_213