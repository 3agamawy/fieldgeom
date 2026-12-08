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
> | L1 | **Features, face names and datums are records beside the graph** (`fg::graph`, `graph/feature.h`) **and are stored in the shape file** (members `datums` and `features`). The file version stays 1: a file without them reads as before | One model and one file. The records add no evaluation code, so no result of the field can change because of them | Medium: files will hold them |

Open in VS Code: [docs/DECISIONS.md:193](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:193)
<!-- context:end -->

## Connections
- [[P2 criterion 28 coverage, every surface leads somewhere]] - `references` [EXTRACTED]
- [[Part 2c, weaker than asked and not built no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31