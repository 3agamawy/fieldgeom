---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 200"
location: "L131"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_200
---

# R5: bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P6 | **The STEP reader's knowledge of entity names and attribute orders comes from the public EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as distributed in the STEPcode repository** (downloaded 2026-12-03 into `docs/refs/express/`, not committed). `tools/express_attrs.py` extracts the orders and checks `src/step/entity_table.inc` against all four: 135 ent …

Open in VS Code: [docs/DECISIONS.md:131](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:131)
<!-- context:end -->

## Connections
- [[Not verified, and known limits no independent reader, implied knots, chord-tolerance drawing, boxes hold vertices and edges only]] - `references` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[The bounding box holds vertices and edges, with warnings where faces may bulge beyond their edges]] - `semantically_similar_to` [INFERRED]
- [[extent_of()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_200