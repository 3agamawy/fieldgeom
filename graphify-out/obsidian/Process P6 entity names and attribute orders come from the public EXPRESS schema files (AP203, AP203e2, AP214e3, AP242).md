---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Format Sources and Process"
location: "L117"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Format_Sources_and_Process
---

# Process P6: entity names and attribute orders come from the public EXPRESS schema files (AP203, AP203e2, AP214e3, AP242)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The ISO text is paywalled; a table that a script can check does not depend on memory

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P6 | **The STEP reader's knowledge of entity names and attribute orders comes from the public EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as distributed in the STEPcode repository** (downloaded 2026-12-03 into `docs/refs/express/`, not committed). `tools/express_attrs.py` extracts the orders and checks `src/step/entity_table.inc` against all four: 135 ent …

Open in VS Code: [docs/DECISIONS.md:117](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:117)
<!-- context:end -->

## Connections
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - `references` [EXTRACTED]
- [[Layer 2 what the entities mean, a table of entity types and attribute orders]] - `references` [INFERRED]
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [INFERRED]
- [[The ISO STEP standards are paywalled do not copy their text]] - `references` [EXTRACTED]
- [[entity_table.inc]] - `rationale_for` [EXTRACTED]
- [[express_attrs.py]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Format_Sources_and_Process