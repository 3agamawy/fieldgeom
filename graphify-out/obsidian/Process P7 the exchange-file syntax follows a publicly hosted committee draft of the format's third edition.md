---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Format Sources and Process"
location: "L118"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Format_Sources_and_Process
---

# Process P7: the exchange-file syntax follows a publicly hosted committee draft of the format's third edition

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Line breaks are not significant anywhere, and print-control directives may sit inside strings

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P6 | **The STEP reader's knowledge of entity names and attribute orders comes from the public EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as distributed in the STEPcode repository** (downloaded 2026-12-03 into `docs/refs/express/`, not committed). `tools/express_attrs.py` extracts the orders and checks `src/step/entity_table.inc` against all four: 135 ent …

Open in VS Code: [docs/DECISIONS.md:121](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:121)
<!-- context:end -->

## Connections
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - `references` [EXTRACTED]
- [[Parser]] - `rationale_for` [INFERRED]
- [[Process decisions (P1 to P9)]] - `references` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Format_Sources_and_Process