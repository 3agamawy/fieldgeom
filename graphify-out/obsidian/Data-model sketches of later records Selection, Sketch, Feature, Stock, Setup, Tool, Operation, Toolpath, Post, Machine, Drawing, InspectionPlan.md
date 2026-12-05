---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L116"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Data-model sketches of later records: Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4)
> **4. Data-model sketches for the later records**
>
> Sketches of what the project file will hold. Field names are indicative. The first block of the
> project model (parts, assemblies, resources, graph) is in the architecture, section 12.4.
>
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
>
> Every record refers to geometry by node id or `PatchId`, never by a copy of the geometry. That is
> what lets a toolpath, a dimension or an inspection item say "my input changed" after an edit.
>

Open in VS Code: [docs/PRODUCT_ROADMAP.md:116](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:116)
<!-- context:end -->

## Connections
- [[Every record refers to geometry by node id or PatchId, never by a copy]] - `references` [EXTRACTED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [EXTRACTED]
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - `references` [INFERRED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity