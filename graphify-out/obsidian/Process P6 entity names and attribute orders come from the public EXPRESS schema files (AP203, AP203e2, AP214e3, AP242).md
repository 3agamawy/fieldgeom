---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 200"
location: "L118"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_200
---

# Process P6: entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The ISO text is paywalled; a table that a script can check does not depend on memory

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Numerics
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | N10 | **The sign of an imported solid comes from the nearest face, edge or vertex (Bærentzen and Aanæs 2005). Ray crossing parity is the fallback where that rule cannot decide, and the independent check in tests** | Local, exact for a valid shell, and uses the topology STEP states. Winding numbers are global, approximate and slow, and are kept as the replacement fallback if real files need them  …

Open in VS Code: [docs/DECISIONS.md:118](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:118)
<!-- context:end -->

## Connections
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - `references` [EXTRACTED]
- [[Layer 2 what the entities mean, a table of entity types and attribute orders]] - `references` [INFERRED]
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [INFERRED]
- [[The ISO STEP standards are paywalled do not copy their text]] - `references` [EXTRACTED]
- [[entity_table.inc]] - `rationale_for` [EXTRACTED]
- [[express_attrs.py]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_200