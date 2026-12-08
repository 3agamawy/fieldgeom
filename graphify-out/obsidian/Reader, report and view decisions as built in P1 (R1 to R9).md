---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 144"
location: "L123"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_144
---

# Reader, report and view decisions as built in P1 (R1 to R9)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions
> **Process**
>
> | # | Decision | Why |
> |---|---|---|
> | P1 | **Reference papers were taken only from the brief's links and legitimate open copies.** A suggestion made during the work to use a shadow library was not followed, because the brief rules it out | Brief section 11 |
> | P2 | **Git author identity is set for this repository only** | No global identity existed and commits need one. Nothing global was changed |
> | P3 | **Legal and patent observations are reported in chat only** | Brief section 7 |
> | P4 | **Sample CAD files from anywhere but our own generator stay in `samples/`, which git ignores, and their terms are checked before use** | Brief section 7. Customer files may be confidential |
> | P5 | **Each plan item gets a spec with pass criteria in plain language before it starts, and a report with every measured number when it ends** | Brief sections 5 and 8 |
> | P6 | **The STEP reader's knowledge of entity names and attribute orders comes from the public EXPRESS long-form schema files of AP203, AP203 edition 2, AP214 edition 3 and AP242, as distributed in the STEPcode repository** (downloaded 2026-12-03 into `docs/refs/express/`, not committed). `tools/express_attrs.py` extracts the orders and checks `src/step/entity_table.inc` against all four: 135 ent …
> | P7 | **The exchange-file syntax follows the grammar of the format's third edition as found in a publicly hosted committee draft (ISO TC 184/SC 4/WG 11 N304). Facts were taken, no text.** Two consequences that are easy to get wrong: line breaks are not significant anywhere, even inside a token, and print-control directives may sit inside strings | The draft is not the published standard. Differen …
> | P8 | **Assembly placement follows the PDM Schema Usage Guide, release 4.3 (public at the implementor forum's site): `rep_1` and `transform_item_1` belong to the component, `rep_2` and `transform_item_2` to the assembly, and the transform takes item 1 onto item 2.** The reader also checks which representation each placement is a member of, and reports files that have them the other way round | Th …
> | P9 | **Public sample files in use, all in `samples/` and none committed: 33 files of the NIST PMI test cases (the NIST page states they "can be used without any restrictions"), and 4 single files plus one multi-file assembly from the implementor forum's test rounds as found in the STEPcode repository (no terms stated for them: used for local reading tests only)** | Real exporter output from at l …
>

Open in VS Code: [docs/DECISIONS.md:124](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:124)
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

#graphify/concept #graphify/EXTRACTED #community/Community_144