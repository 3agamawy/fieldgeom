---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 215"
location: "L193"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_215
---

# L11: every face of the shape is in a feature or listed as unrecognised; an import starts with every face unrecognised; recognition is not built

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L9 | **Undo and redo move along a list of whole shapes. An edit after an undo drops what was undone** | A shape is a value, so there is no inverse operation to get wrong. The architecture's branches are not needed before there is a UI that shows them | Cheap |

Open in VS Code: [docs/DECISIONS.md:193](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:193)
<!-- context:end -->

## Connections
- [[P2 criterion 28 coverage, every surface leads somewhere]] - `references` [EXTRACTED]
- [[Part 2c, weaker than asked and not built no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_215