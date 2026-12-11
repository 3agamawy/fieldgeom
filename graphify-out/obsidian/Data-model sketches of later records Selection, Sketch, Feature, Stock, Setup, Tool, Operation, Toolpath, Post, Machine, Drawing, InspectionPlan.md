---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Community 3"
location: "L116"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Data-model sketches of later records: Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 3. Hooks: what each earlier item must leave in place
> | Item | Hook | Used later by |
> |---|---|---|
> | P1 | The importer interface returns diagnostics, an entity census, units, the assembly tree and the source entity of every face. Face names in the file are kept | Q1.4, Q1.5, Q4.4, every later importer |
> | P1, P2 | The engine facade, the job context and the command log exist from the first import, even while "import" is the only command. The project file carries a schema version | everything |
> | P2 | Every result carries a `PatchId`. Each imported solid has a face table with a geometric signature. The graph has a canonical text form | Q1.3 face selection, Q2.3 target faces, Q4.2, Q5.1 |
> | P2 | Selections are stored in the project as lists of `PatchId`, not as screen state | Q2.3, Q4.2, Q5.1 |
> | P3 | Nothing above the backend interface knows which GPU technology is used. Cache builds are jobs and can be cancelled | every option for where the GPU runs |
> | P4 | The service protocol is versioned from its first release. Picking returns `PatchId` and `ElementRef`. Meshes carry patch ids. The UI keeps no model state of its own | the Q1 to Q5 front ends |
> | P5 | B-spline faces become evaluated faces, so real parts are complete | Q2 on real customer parts |
> | P6 | The census of your real files, and the data needed to match faces between two exports of the same part | Q1.5, re-import of revised designs under existing toolpaths |
> | C1, C2 | A sweep is a leaf with the move index as its instance. Cells record the first move that cut them | Q2.4, Q3.3 |
> | C3 | The toolpath format keeps arcs as arcs and the tool axis as a direction. A tool is a record with a profile. Stock is a field node. A setup has a frame even while there is only one. The G-code reader sits behind an interface | Q2.1, Q2.2, Q3.1, Q3.3 |
> | C4 | A strategy is a function from (target faces, stock, tool, parameters, job context) to a toolpath, registered by name | Q2.3 |
> | M4 | Motion is expressed as tool poses over time, independent of any machine | Q2.3 5-axis, Q2.5, Q3.2 |
> | M5 | Curves traced on fields are a reusable result type with identity | Q2.3, Q4.1 |
> | M6 | Accessibility is a query with a bound, not a voxel map | Q2.3 tool orientation, Q5.2 |
> | M7 | Feature history as a view, sketch profiles, blends, mass properties, complete meshing, names for split faces | Q1, Q4 |
>

Open in VS Code: [docs/PRODUCT_ROADMAP.md:135](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:135)
<!-- context:end -->

## Connections
- [[Every record refers to geometry by node id or PatchId, never by a copy]] - `references` [EXTRACTED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [EXTRACTED]
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - `references` [INFERRED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_3