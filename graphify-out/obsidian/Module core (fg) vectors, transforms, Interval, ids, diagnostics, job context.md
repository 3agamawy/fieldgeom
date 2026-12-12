---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L87"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Module core (fg): vectors, transforms, Interval, ids, diagnostics, job context

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **2. Layers and modules**
>
> | Layer | Module | Namespace | Contents | Depends on |
> |---|---|---|---|---|
> | kernel | core | `fg` | vectors, boxes, rigid transforms, `Interval`, ids, status enums, seeded RNG, diagnostics, the progress and cancellation context | nothing |
> | kernel | graph | `fg::graph` | nodes, parameters, editing, validation, distance-class inference, serialization, diff; from step 2c the feature records, the commands and their history | core |
> | kernel | prim | `fg::prim` | one kernel per primitive: value, range, gradient, closest point | core |
> | kernel | brep (new) | `fg::brep` | neutral B-rep data, topology validation, the face-set kernel: closest point on trimmed faces, in-trim test, sign, face hierarchy | core, prim |
> | kernel | sweep (new, Phase 2, milestone 1) | `fg::sweep` | the shape of a tool as round stages in `(r, z)` with interval numbers (`profile.h`), straight moves, the method for them behind `SweepMethod`, and the swept solid of a tool along its moves as a field (`sweep.h`). Planned: arcs (C3), general motion (M4) | core |
> | kernel | compile | `fg::compile` | lowering a graph to a program (tape), pruned sub-programs | graph, prim, brep, sweep |
> | kernel | boundary (new, 2026-12-07) | `fg::boundary` | the faces, edges and corners of a part designed here, worked out from its program as a read-only `brep` solid with exact distances (`DECISIONS.md`, U33 and G32) | compile |
> | kernel | eval | `fg::eval` | evaluator interface, CPU reference backend, certificates; since Phase 2 the limits of memory and time as a layer over any evaluator (`budget.h`, step #33) | compile |
> | kernel | cache | `fg::cache` | spatial index interface and implementations | eval |
> | kernel | query | `fg::query` | probe, closest point, casts, slices, clearance, deviation, mass properties; since Phase 1.5 the curvature of the one face that wins at a point (`curvature.h`, step #10); since Phase 2 the certified height search of C1 (`highest_point`) | cache |
> | kernel | feature (new, step 2c) | `fg::feature` | the state of every feature and the coverage of the surfaces, worked out from the field. The feature records themselves are in graph. Since Phase 1.5 also the round features of an imported part, read by the side the material is on (`recognise.h`, step #23), and their edits as field operations: a plug joined on and a cutter taken away (`edit.h`, st …
> | kernel | view (new, Phase 1.5) | `fg::view` | the two new ways to form the surface (step #8): the cells of one fixed grid that may hold surface (`cells.h`), the direct view with a ray a pixel, which takes a cut plane with the camera (`direct.h`), and the kept surface points with their refill after an edit (`witness.h`). A point stands for a flat piece of the surface: the disc of its footprint, c …
> | kernel | mesh (first version in step 3, for display) | `fg::mesh` | feature-preserving extraction; since Phase 1.5 also a mesh for export with its sharp edges where two records meet, and the creases of a shape (`export.h`, steps #12 and #10), beside the display mesh | query, view |
> | kernel | scan (new, Phase 1.5) | `fg::scan` | a scan against a part: deviations by status, and how much of every face the scan covers (step #9) | eval, io |
> | kernel | dfm (new, Phase 1.5) | `fg::dfm` | the questions a milled part is judged by, as geometry only: clearance and interference of two bodies, wall thickness, corner radius against a tool, reach from a direction (step #11) | query, view, mesh |
> | kernel | gpu (P3) | `fg::gpu` | CUDA backend | compile, eval, cache interfaces |
> | import | io (new, P1) | `fg::io` | importer and exporter interfaces, byte sources and sinks, import results, entity census | core, brep |
> | import | step (new, P1) | `fg::step` | ISO 10303-21 parser, mapping of AP203, AP214 and AP242 entities to B-rep data, units, assembly tree | core, brep, io |
> | product | project (new) | `fg::project` | project model, commands, revisions, stored resources | graph, brep, io |
> | product | process (new, Phase 2, milestone 1; the name is held since step #6) | `fg::process` | built: the stock, a starting shape minus what the tools swept, with a state after every move and what an answer may claim (`stock.h`, step #31), and the frames of a setup from machine zero to a tilted work frame (`frames.h`, step #32). Planned: what a machine is told about a cut: feeds, spindle speeds …
> | product | motion (planned, Phase 2; the name is held since step #6) | `fg::motion` | a toolpath in time: velocity, acceleration, jerk and the distance along the path | process, the kernel modules |
> | product | api (new) | `fg::api` | engine facade, job system, importer and exporter registry; since Phase 1.5 `api::Document`, the open model with its history and one state number that goes up with every edit (`document.h`, steps #24 to #27), and the checks of steps #9 to #11 as requests (`checks.h`) | all of the above |
> | client | service (new, P4) | `fg_service` executable | HTTP and event stream over the facade | api |
> | client | bindings (P2) | Python `fieldgeom` | ctypes and NumPy over a small C interface to the facade (`DECISIONS.md`, G34). Since step #20, first part, also `fieldgeom.shapes`: plain Python that writes a design as a shape file, with no call into the engine (G64) | api |
> | client | cli (P1) | `fg` executable | inspect a STEP file, run test cases and benchmarks | api |
> | client | web (new, P4) | `web/`, TypeScript | browser UI | the service protocol only |
>
> Rules:
>
> - A module may use only the modules named in its "Depends on" cell, and what those depend on.
> - `graph` is pure data and knows nothing about how leaves are evaluated.
> - `step` knows nothing about fields and `brep` knows nothing about STEP. The reader produces neutral
>   B-rep data. A second CAD format later is a second importer, not a change to the kernel.
> - Clients contain no geometry code. Anything a client needs computed, it asks the engine for. That
>   is what keeps every UI, including the Phase 1 viewer, replaceable.
> - The field is geometry alone (step #6). No kernel or import module includes `process` or
>   `motion`, and none holds one of their terms: a feed, a spindle speed, a velocity, an
>   acceleration, a jerk. The build check refuses both, and a test plants each fault and sees it
>   refused (`tools/check_layering.cmake`). The shape of a tool and the places it takes are geometry
>   and stay in the kernel (`sweep`, `brep/brick_score.h`). What the machine does in time is not.
>   An answer holds a distance, its bound, a direction, a status and a provenance record, and the
>   record is never read back by an evaluator: two designs that differ only in their ids give the
>   same numbers bit for bit (`tests/field_apart_test.cpp`).
> - Nothing of second order runs through the tree on the GPU (step #10). A curvature is asked of
>   the one face that wins at a point, on the processor. The build check refuses a Hessian, a
>   second derivative or a curvature in the GPU's code, and a curvature header outside `query`,
>   `mesh`, `dfm` and `api` (`tools/check_layering.cmake`).
>

Open in VS Code: [docs/ARCHITECTURE.md:87](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:87)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `references` [EXTRACTED]
- [[Module graph (fggraph) nodes, parameters, editing, validation, distance classes, serialization, diff; from step 2c the feature records, the commands and their history]] - `references` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [EXTRACTED]
- [[Module prim (fgprim) one kernel per primitive]] - `references` [EXTRACTED]
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - `references` [EXTRACTED]
- [[Module sweep (fgsweep, Phase 2) tool profile, motion, sweep methods]] - `references` [EXTRACTED]
- [[diagnostic.h]] - `implements` [INFERRED]
- [[job.h]] - `implements` [INFERRED]
- [[vec.h]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3