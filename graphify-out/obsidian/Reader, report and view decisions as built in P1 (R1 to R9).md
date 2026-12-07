---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 38"
location: "L123"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_38
---

# Reader, report and view decisions as built in P1 (R1 to R9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Process
> | # | Decision | Why |
> |---|---|---|
> | P6 | **The STEP reader's knowledge of entity names and attribute orders comes from the public EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as distributed in the STEPcode repository** (downloaded 2026-12-03 into `docs/refs/express/`, not committed). `tools/express_attrs.py` extracts the orders and checks `src/step/entity_table.inc` against all four: 135 ent …

Open in VS Code: [docs/DECISIONS.md:123](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:123)
<!-- context:end -->

## Connections
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - `references` [EXTRACTED]
- [[R2 a part is one group of representations that describe the same shape]] - `references` [EXTRACTED]
- [[R3 a saved view (draughting model) places nothing]] - `references` [EXTRACTED]
- [[R4 B-spline curves of edges are read as data, for drawing and measuring only]] - `references` [EXTRACTED]
- [[R5 bounding boxes hold vertices and edges; faces that can bulge beyond their edges are counted, not guessed]] - `references` [EXTRACTED]
- [[R6 the JSON report has a fixed layout and is compared byte for byte with a stored copy]] - `references` [EXTRACTED]
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - `references` [EXTRACTED]
- [[R8 fg view holds its data as JSON in inert script blocks and builds all text with textContent]] - `references` [EXTRACTED]
- [[R9 the reader stops after a fixed amount of work per file and says so]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_38