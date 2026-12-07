---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 53"
location: "L195"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_53
---

# L13: fg features lists features, states, datums, unrecognised surfaces and reference counts; --set name=value tries an edit without writing the file

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L6 | **A reference is resolved by its name only**: found by name, waiting (its maker is suppressed), missing (its maker was deleted) or not found. There is no code that picks the nearest face | P2 criterion 27. A reference that moves to another face without a word is the worst failure of history-based CAD | Costly to weaken: models would start to depend on guesses |

Open in VS Code: [docs/DECISIONS.md:195](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:195)
<!-- context:end -->

## Connections
- [[features.cpp]] - `rationale_for` [INFERRED]
- [[fgmodel.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_53