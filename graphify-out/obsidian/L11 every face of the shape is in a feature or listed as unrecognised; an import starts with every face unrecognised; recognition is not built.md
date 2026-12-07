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
> | L4 | **A face is looked at by sampling the field** (`feature/check.h`): 20,000 seeded points per primitive (4,000 per imported solid) are put on the surface of its leaf, and the whole shape is evaluated there. A point shows when the field is zero within 1e-9 mm and the answer names that face. A round face is cut into 72 sectors of 5 degrees | There is no B-rep to look a face up in, and this uses …

Open in VS Code: [docs/DECISIONS.md:193](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:193)
<!-- context:end -->

## Connections
- [[P2 criterion 28 coverage, every surface leads somewhere]] - `references` [EXTRACTED]
- [[Part 2c, weaker than asked and not built no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31