---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Exchange-File Records"
location: "L196"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# L15: a new module, feature (fg::feature), above eval and beside query in the layering

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L15 | **A new module, `feature`** (`fg::feature`), above `eval` and beside `query` in the layering | Working out a state needs the compiled field. The records themselves stay in `graph`, which knows nothing about evaluation | Cheap |

Open in VS Code: [docs/DECISIONS.md:196](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:196)
<!-- context:end -->

## Connections
- [[Module feature (fgfeature, new in step 2c) the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph]] - `references` [EXTRACTED]
- [[featurecheck.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Exchange-File_Records