---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L193"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L11: every face of the shape is in a feature or listed as unrecognised; an import starts with every face unrecognised; recognition is not built

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L10 | **A node whose removal would leave a Boolean with too few inputs cannot be removed alone.** A feature whose maker or face node is gone is not an error in a file: it is the state "missing" | The graph's rules are not relaxed for the feature layer. A file must be able to hold a model that waits for a repair | Cheap |

Open in VS Code: [docs/DECISIONS.md:193](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:193)
<!-- context:end -->

## Connections
- [[P2 criterion 28 coverage, every surface leads somewhere]] - `references` [EXTRACTED]
- [[Part 2c, weaker than asked and not built no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31