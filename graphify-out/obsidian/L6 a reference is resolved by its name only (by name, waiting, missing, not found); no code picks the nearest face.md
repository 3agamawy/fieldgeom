---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 123"
location: "L187"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_123
---

# L6: a reference is resolved by its name only (by name, waiting, missing, not found); no code picks the nearest face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L6 | **A reference is resolved by its name only**: found by name, waiting (its maker is suppressed), missing (its maker was deleted) or not found. There is no code that picks the nearest face | P2 criterion 27. A reference that moves to another face without a word is the worst failure of history-based CAD | Costly to weaken: models would start to depend on guesses |

Open in VS Code: [docs/DECISIONS.md:187](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:187)
<!-- context:end -->

## Connections
- [[P2 criterion 27 names and status; a reference is never silently moved to something else]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_123