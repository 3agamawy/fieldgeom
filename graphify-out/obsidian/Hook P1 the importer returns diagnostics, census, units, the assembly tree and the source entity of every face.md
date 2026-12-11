---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Community 100"
location: "L100"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_100
---

# Hook P1: the importer returns diagnostics, census, units, the assembly tree and the source entity of every face

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 2. Proposed breakdown of Phase 4 › #21 and #22, the two steps added on 2026-12-10
> | Step | Delivers | Needs |
> |---|---|---|
> | #21 Derivatives by parameter, and boundary integrals | a model fitted to a cloud of scan points for Q5.3: the real diameter of a machined hole, a tool-wear offset, the tilt of an axis. Sensitivities for optimising mass, wall thickness and toolpaths in Q2 | named parameters (P2). The certified distance tier |
> | #22 Meshes with a certified tolerance, and selective STEP export | 3MF and STL meshes with a bound on their distance from the field, grouped by face, for Q1 and Q4. STEP export of the faces that have an exact analytic form, confirmed by you on 2026-12-10 (`docs/DECISIONS.md`, U39) | exporter plugins. M5 curve tracing for the loops of the faces |

Open in VS Code: [docs/PRODUCT_ROADMAP.md:101](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:101)
<!-- context:end -->

## Connections
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - `references` [EXTRACTED]
- [[ImportResult]] - `implements` [INFERRED]
- [[P1 STEP reader (own, read-only)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_100