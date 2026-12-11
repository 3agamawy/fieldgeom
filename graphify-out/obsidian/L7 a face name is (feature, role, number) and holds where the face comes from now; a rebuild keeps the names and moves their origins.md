---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L189"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L7: a face name is (feature, role, number) and holds where the face comes from now; a rebuild keeps the names and moves their origins

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L6 | **A reference is resolved by its name only**: found by name, waiting (its maker is suppressed), missing (its maker was deleted) or not found. There is no code that picks the nearest face | P2 criterion 27. A reference that moves to another face without a word is the worst failure of history-based CAD | Costly to weaken: models would start to depend on guesses |

Open in VS Code: [docs/DECISIONS.md:202](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:202)
<!-- context:end -->

## Connections
- [[Face names are stored as data; a name that cannot be found never falls back to the nearest face]] - `references` [EXTRACTED]
- [[feature.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31