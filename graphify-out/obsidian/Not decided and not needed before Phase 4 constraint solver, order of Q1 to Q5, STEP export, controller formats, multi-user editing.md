---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Community 84"
location: "L150"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_84
---

# Not decided and not needed before Phase 4: constraint solver, order of Q1 to Q5, STEP export, controller formats, multi-user editing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 4. Data-model sketches for the later records
> ```
> Selection      id, name, items: [ PatchId, optional ElementRef ]
>
> Sketch         id, plane (frame), entities: [ line | arc | circle, by parameter ids ],
>                constraints: [ kind, entity refs, optional dimension parameter ],
>                output: Profile2D node
> Feature        id, name, kind, node ids it owns, input selections, suppressed
>
> Stock          id, base (NodeId), material name
> Setup          id, target (part or assembly), stock, wcs (frame), fixture (NodeId), machine id
> Tool           id, name, cutting profile (Profile2D), holder profile, flutes, defaults
> Operation      id, setup, tool, strategy name, parameters, targets (Selection), order index
> Toolpath       id, operation, source revision, moves: [ Move ]         (architecture section 14)
> Post           id, controller name, options
>
> Machine        id, name, axes: [ name, linear | rotary, direction, limits, parent ],
>                links: [ axis, solid (NodeId) ], tool-side chain, table-side chain
>
> Drawing        id, sheets: [ size, views: [ model revision, direction, scale, section plane ],
>                dimensions: [ kind, references (PatchId, ElementRef), placement ] ]
>
> InspectionPlan id, target, items: [ Selection, characteristic, nominal, tolerance ],
>                probe (radius, stylus), points: [ position, approach direction, PatchId ]
> InspectionRun  id, plan, measured points, deviations with bounds
> ```

Open in VS Code: [docs/PRODUCT_ROADMAP.md:150](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:150)
<!-- context:end -->

## Connections
- [[A design made in Q1 cannot be exported as STEP]] - `references` [EXTRACTED]
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - `references` [EXTRACTED]
- [[Order of Q1 to Q5 a machining-first order would reach G-code sooner; the user chooses]] - `references` [EXTRACTED]
- [[Q1.2 Sketcher (needs a 2D constraint solver, the largest new component in Q1)]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_84