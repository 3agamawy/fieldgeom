---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "rationale"
community: "Community 3"
location: "L147"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_3
---

# Every record refers to geometry by node id or PatchId, never by a copy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** That lets a toolpath, a dimension or an inspection item say that its input changed after an edit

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

Open in VS Code: [docs/PRODUCT_ROADMAP.md:147](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:147)
<!-- context:end -->

## Connections
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3