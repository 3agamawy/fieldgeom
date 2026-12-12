---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 228"
location: "L158"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_228
---

# F14: determinism is checked against stored digests, written by one compiler and checked by both

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P6 | **The STEP reader's knowledge of entity names and attribute orders comes from the public EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as distributed in the STEPcode repository** (downloaded 2026-12-03 into `docs/refs/express/`, not committed). `tools/express_attrs.py` extracts the orders and checks `src/step/entity_table.inc` against all four: 135 ent …

Open in VS Code: [docs/DECISIONS.md:158](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:158)
<!-- context:end -->

## Connections
- [[determinism_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_228