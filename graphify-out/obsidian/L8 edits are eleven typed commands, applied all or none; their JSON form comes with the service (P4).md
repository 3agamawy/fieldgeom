---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Diagnostics Counts"
location: "L189"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# L8: edits are eleven typed commands, applied all or none; their JSON form comes with the service (P4)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L8 | **Edits are eleven typed commands, applied all or none** (`graph/history.h`). The shape that results must pass the graph's own rules and the records' rules, or nothing is changed. Their JSON form comes with the service (P4), under the names already given | `ARCHITECTURE.md`, section 12.3. Nothing can leave a shape half edited | Cheap |

Open in VS Code: [docs/DECISIONS.md:189](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:189)
<!-- context:end -->

## Connections
- [[Commands as built in step 2c eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4)]] - `references` [EXTRACTED]
- [[Part 2c, weaker than asked and not built no recognition in imports, no JSON commands, no branches, datums are fixed numbers, the view page shows no features, the true box was not measured]] - `references` [EXTRACTED]
- [[history.h]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostics_Counts