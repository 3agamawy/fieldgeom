---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "document"
community: "Community 73"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_73
---

# docs/PRODUCT_ROADMAP.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/PRODUCT_ROADMAP.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md) · 179 lines

Recent commits:

- 2026-12-10 · `98917dd85` · docs: STEP export and cutting force planned, first part of the Python layer moved to Phase 1
- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references
- 2026-12-05 · `3d4ec6f41` · docs: step 2 starts, with fields without STEP and the feature layer
- 2026-12-03 · `f2f02f1e9` · Add the product roadmap proposal for Phase 4

### Full text

#### Product roadmap (Phase 4)

**Status: proposal, plan only.** Nothing in Phase 4 is built before you approve this document, and
the brief says it is updated after Phase 3. Its purpose today is narrower: to list what Phases 1
to 3 must leave in place so that nothing has to be rebuilt later. Everything here is an interface
or a data-model sketch. No effort or date in it is an estimate I can stand behind yet.

**2026-12-10.** This page breaks down Phase 4 only. The whole plan, every phase and step in one
sequence, is in [[ROADMAP|ROADMAP.md]]. On that day you added 22 steps to it, #1 to #22. Two of
them stand in Phase 4 and are in section 2 below: #21 (derivatives by parameter, and boundary
integrals) and #22 (meshes with a certified tolerance, and selective STEP export). A step of
Phase 1.5 meets this page as well: #9 (scan read-outs by status, and coverage per face) prepares
Q5.3. Step #22 went against one line of section 2 below and against brief section 6. You confirmed
it the same day (`docs/DECISIONS.md`, U39), and both are changed.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

##### 1. What stays fixed from Phase 1 to Phase 4

These are the properties of the engine that the product is built on. Each is in
`docs/ARCHITECTURE.md`.

| Property | Where | Why the product needs it |
|---|---|---|
| One geometric model: the field graph | sections 3 to 5 | design, stock, tools, fixtures and machine parts are the same kind of object, so every query works on all of them |
| Every result has an error bound and a status | section 6 | simulation, collision and inspection results can be trusted or are marked as not certified |
| Identity on every result (`PatchId`) | section 9 | selecting faces, attaching dimensions, tracing a surface point to the move that cut it |
| Every change is a command, every state a revision | section 12.3 | undo and redo, history, scripts, later collaboration |
| Long work runs as cancellable jobs | section 12.2 | the interface never freezes |
| Clients contain no geometry code | section 2 | the Phase 1 viewer and the Phase 4 applications are different front ends of one engine |
| Importers, exporters and post-processors are plugins | sections 12.5, 14 | a new CAD format or a new controller is an addition, not a change |

##### 2. Proposed breakdown of Phase 4

The brief names five items, Q1 to Q5, and you added two steps on 2026-12-10, #21 and #22. Each of
the five is split into steps that can be reviewed separately. "Needs" lists what must already
exist.

###### Q1. CAD application

| Step | Delivers | Needs |
|---|---|---|
| Q1.1 Feature tree | the graph shown as an ordered, named list of features: rename, suppress, reorder where valid, roll back | M7 history view |
| Q1.2 Sketcher | 2D sketches of lines, arcs and circles with constraints and dimensions, producing closed profiles | `Profile2D` (already needed for tools in C1). **A 2D constraint solver, which is the largest new component in Q1** |
| Q1.3 Features | extrude, revolve, hole, pattern, shell, blends between selected faces | M7 node kinds. Face selection by `PatchId` |
| Q1.4 Assemblies | parts placed by transforms, then by mates between selected faces | the assembly model of P1. A 3D mate solver later |
| Q1.5 Imported parts as a base | an imported STEP solid used as the first feature, with field features added to it (cuts, bosses, global offsets) | the face-set leaf of P2 |

Two consequences of decisions already made, stated here so they are not a surprise later:

- **A design made in Q1 leaves as STEP only for its faces of exact analytic form.** Until
  2026-12-10 this line said that a design cannot be exported as STEP at all, because the brief
  ruled out STEP export and a B-rep kernel. Step #22 of the plan ([[ROADMAP|ROADMAP.md]]) changed
  that, and you confirmed it (`docs/DECISIONS.md`, U39): a selective export, written by the engine
  itself, of the faces that have an exact analytic form. What other faces do in such a file is
  settled in the step's spec. A design can also be exported as a mesh, as drawings and as
  toolpaths. The B-rep kernel stays ruled out.
- **Local edits of imported geometry are not available** (move this face, delete this fillet).
  Those are B-rep modeling operations. What works on an imported part is adding and removing
  material with field features.

###### Q2. CAM application

| Step | Delivers | Needs |
|---|---|---|
| Q2.1 Setups | work coordinate system, fixture, stock from a box, a cylinder, an imported model or **the result of the previous setup** | project model. The stock field of C2. A previous setup's stock is already a field, so rest material needs no conversion |
| Q2.2 Tool library | tools with cutting profile, holder, flutes, default feeds and speeds | the tool record and `ToolProfile` of C3 |
| Q2.3 Operations | roughing, finishing, 3+2 and continuous 5-axis, each producing a controller-neutral toolpath as a job | the strategy interface of C4. M5 for engagement control, M6 for tool orientation |
| Q2.4 Simulation view | playback, remaining stock against the design, gouge and collision flags, "which move cut this" | C3 |
| Q2.5 Machine models | kinematics, travel limits, machine and fixture collision | the machine-model interface (architecture section 14). `query::clearance` |

###### Q3. Output

| Step | Delivers | Needs |
|---|---|---|
| Q3.1 Post-processor framework | the interface, a generic 3-axis ISO post, the map from moves to program lines | the toolpath format of C3 |
| Q3.2 Mazak ISO post | programs for the VARIAXIS 630-5X with the M640M control | Q2.5 for that machine. **Information from you**: which control options the machine has, and sample programs that run on it today |
| Q3.3 Verifying emitted G-code | the post's own output read back, swept and compared with the simulation of the neutral toolpath | the G-code reader of C3, extended to the post's dialect |
| Q3.4 Posts for our own controllers | one post per controller | the controllers' program format |

###### Q4. Drawings and 2D import

| Step | Delivers | Needs |
|---|---|---|
| Q4.1 Views and sections | projected views with visible and hidden edges, sections with hatching | M5 curve tracing for edges and silhouettes. M7 meshing with identity |
| Q4.2 Dimensions and annotations | dimensions attached to faces and edges, following the model through edits | `PatchId` and `ElementRef`. M7 naming of split faces |
| Q4.3 Drawing output | DXF and PDF | exporter plugins |
| Q4.4 DXF, DWG and PDF import | 2D geometry brought into sketches | importer plugins. **Third-party readers for DWG and PDF carry licences that must be checked before any is considered** |

###### Q5. Inspection (CMM)

| Step | Delivers | Needs |
|---|---|---|
| Q5.1 Inspection plan | features to measure, chosen by face, with tolerances | `PatchId` selection |
| Q5.2 Probe paths | collision-free probe moves and contact points | `sphere_cast`, `clearance`, M6 accessibility |
| Q5.3 Deviation reports | measured points against the design, grouped by face, with the engine's bound stated next to each figure | the certified distance tier. P4 already shows a deviation map |
| Q5.4 Output for measuring machines | probe programs in the format your machines read | **Information from you**: which machines and software |

###### #21 and #22, the two steps added on 2026-12-10

| Step | Delivers | Needs |
|---|---|---|
| #21 Derivatives by parameter, and boundary integrals | a model fitted to a cloud of scan points for Q5.3: the real diameter of a machined hole, a tool-wear offset, the tilt of an axis. Sensitivities for optimising mass, wall thickness and toolpaths in Q2 | named parameters (P2). The certified distance tier |
| #22 Meshes with a certified tolerance, and selective STEP export | 3MF and STL meshes with a bound on their distance from the field, grouped by face, for Q1 and Q4. STEP export of the faces that have an exact analytic form, confirmed by you on 2026-12-10 (`docs/DECISIONS.md`, U39) | exporter plugins. M5 curve tracing for the loops of the faces |

###### Order

Q2 and Q3 rest on Phase 2 and on M4 to M6. Q1 rests on M7. Q4 rests on M5 and M7. Q5 rests on
queries that exist from Phase 1 on. The brief's numbering is one possible order. A machining-first
order (Q2, Q3, Q5, then Q1, Q4) would reach "G-code for our own controllers" sooner. #21 goes with
Q5 and Q2, and #22 with Q1 and Q4. This is yours to choose when this page is updated after
Phase 3.

##### 3. Hooks: what each earlier item must leave in place

This is the part of the roadmap that matters now. Each hook is small. Each is cheap when its item
is built and expensive to add afterwards.

| Item | Hook | Used later by |
|---|---|---|
| P1 | The importer interface returns diagnostics, an entity census, units, the assembly tree and the source entity of every face. Face names in the file are kept | Q1.4, Q1.5, Q4.4, every later importer |
| P1, P2 | The engine facade, the job context and the command log exist from the first import, even while "import" is the only command. The project file carries a schema version | everything |
| P2 | Every result carries a `PatchId`. Each imported solid has a face table with a geometric signature. The graph has a canonical text form | Q1.3 face selection, Q2.3 target faces, Q4.2, Q5.1 |
| P2 | Selections are stored in the project as lists of `PatchId`, not as screen state | Q2.3, Q4.2, Q5.1 |
| P3 | Nothing above the backend interface knows which GPU technology is used. Cache builds are jobs and can be cancelled | every option for where the GPU runs |
| P4 | The service protocol is versioned from its first release. Picking returns `PatchId` and `ElementRef`. Meshes carry patch ids. The UI keeps no model state of its own | the Q1 to Q5 front ends |
| P5 | B-spline faces become evaluated faces, so real parts are complete | Q2 on real customer parts |
| P6 | The census of your real files, and the data needed to match faces between two exports of the same part | Q1.5, re-import of revised designs under existing toolpaths |
| C1, C2 | A sweep is a leaf with the move index as its instance. Cells record the first move that cut them | Q2.4, Q3.3 |
| C3 | The toolpath format keeps arcs as arcs and the tool axis as a direction. A tool is a record with a profile. Stock is a field node. A setup has a frame even while there is only one. The G-code reader sits behind an interface | Q2.1, Q2.2, Q3.1, Q3.3 |
| C4 | A strategy is a function from (target faces, stock, tool, parameters, job context) to a toolpath, registered by name | Q2.3 |
| M4 | Motion is expressed as tool poses over time, independent of any machine | Q2.3 5-axis, Q2.5, Q3.2 |
| M5 | Curves traced on fields are a reusable result type with identity | Q2.3, Q4.1 |
| M6 | Accessibility is a query with a bound, not a voxel map | Q2.3 tool orientation, Q5.2 |
| M7 | Feature history as a view, sketch profiles, blends, mass properties, complete meshing, names for split faces | Q1, Q4 |

##### 4. Data-model sketches for the later records

Sketches of what the project file will hold. Field names are indicative. The first block of the
project model (parts, assemblies, resources, graph) is in the architecture, section 12.4.

```
Selection      id, name, items: [ PatchId, optional ElementRef ]

Sketch         id, plane (frame), entities: [ line | arc | circle, by parameter ids ],
               constraints: [ kind, entity refs, optional dimension parameter ],
               output: Profile2D node
Feature        id, name, kind, node ids it owns, input selections, suppressed

Stock          id, base (NodeId), material name
Setup          id, target (part or assembly), stock, wcs (frame), fixture (NodeId), machine id
Tool           id, name, cutting profile (Profile2D), holder profile, flutes, defaults
Operation      id, setup, tool, strategy name, parameters, targets (Selection), order index
Toolpath       id, operation, source revision, moves: [ Move ]         (architecture section 14)
Post           id, controller name, options

Machine        id, name, axes: [ name, linear | rotary, direction, limits, parent ],
               links: [ axis, solid (NodeId) ], tool-side chain, table-side chain

Drawing        id, sheets: [ size, views: [ model revision, direction, scale, section plane ],
               dimensions: [ kind, references (PatchId, ElementRef), placement ] ]

InspectionPlan id, target, items: [ Selection, characteristic, nominal, tolerance ],
               probe (radius, stylus), points: [ position, approach direction, PatchId ]
InspectionRun  id, plan, measured points, deviations with bounds
```

Every record refers to geometry by node id or `PatchId`, never by a copy of the geometry. That is
what lets a toolpath, a dimension or an inspection item say "my input changed" after an edit.

##### 5. Not decided, and not needed before Phase 4

- Which constraint solver the sketcher uses, written by us or licensed.
- The order of Q1 to Q5.
- What a STEP file written by step #22 holds for faces that have no exact analytic form. That
  STEP export is planned at all was decided on 2026-12-10 (`docs/DECISIONS.md`, U39).
- The Mazak control's options, and the program formats of our own controllers and of the measuring
  machines.
- Multi-user editing. The command log makes it possible. Nothing else is designed for it.
<!-- context:end -->

## Connections
- [[All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)]] - `references` [EXTRACTED]
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - `references` [EXTRACTED]
- [[Hooks what each earlier item must leave in place so that Phase 4 is cheap]] - `references` [EXTRACTED]
- [[Not decided and not needed before Phase 4 constraint solver, order of Q1 to Q5, STEP export, controller formats, multi-user editing]] - `references` [EXTRACTED]
- [[Order of Q1 to Q5 a machining-first order would reach G-code sooner; the user chooses]] - `references` [EXTRACTED]
- [[Phase 4 the CADCAM product, built last_1]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Roadmap status a proposal, plan only; nothing in Phase 4 is built before approval]] - `references` [EXTRACTED]
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_73