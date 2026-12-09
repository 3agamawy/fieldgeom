---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 108"
location: "L83"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_108
---

# Layers and modules (kernel, import, product, client) and their dependency order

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
> | kernel | sweep (Phase 2) | `fg::sweep` | tool profile, motion, sweep methods | core, prim |
> | kernel | compile | `fg::compile` | lowering a graph to a program (tape), pruned sub-programs | graph, prim, brep, sweep |
> | kernel | boundary (new, 2026-12-07) | `fg::boundary` | the faces, edges and corners of a part designed here, worked out from its program as a read-only `brep` solid with exact distances (`DECISIONS.md`, U33 and G32) | compile |
> | kernel | eval | `fg::eval` | evaluator interface, CPU reference backend, certificates | compile |
> | kernel | cache | `fg::cache` | spatial index interface and implementations | eval |
> | kernel | query | `fg::query` | probe, closest point, casts, slices, clearance, deviation, mass properties | cache |
> | kernel | feature (new, step 2c) | `fg::feature` | the state of every feature and the coverage of the surfaces, worked out from the field. The feature records themselves are in graph | eval |
> | kernel | mesh (first version in step 3, for display) | `fg::mesh` | feature-preserving extraction | query |
> | kernel | gpu (P3) | `fg::gpu` | CUDA backend | compile, eval, cache interfaces |
> | import | io (new, P1) | `fg::io` | importer and exporter interfaces, byte sources and sinks, import results, entity census | core, brep |
> | import | step (new, P1) | `fg::step` | ISO 10303-21 parser, mapping of AP203, AP214 and AP242 entities to B-rep data, units, assembly tree | core, brep, io |
> | product | project (new) | `fg::project` | project model, commands, revisions, stored resources | graph, brep, io |
> | product | api (new) | `fg::api` | engine facade, job system, importer and exporter registry | all of the above |
> | client | service (new, P4) | `fg_service` executable | HTTP and event stream over the facade | api |
> | client | bindings (P2) | Python `fieldgeom` | ctypes and NumPy over a small C interface to the facade (`DECISIONS.md`, G34) | api |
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
>

Open in VS Code: [docs/ARCHITECTURE.md:83](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:83)
<!-- context:end -->

## Connections
- [[Client bindings (Python fieldgeom, P2) nanobind wrappers over the facade]] - `references` [EXTRACTED]
- [[Client cli (fg executable, P1)]] - `references` [EXTRACTED]
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - `references` [EXTRACTED]
- [[Client web (TypeScript browser UI, P4) uses the service protocol only]] - `references` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `references` [EXTRACTED]
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - `references` [EXTRACTED]
- [[Module cache (fgcache) spatial index interface and implementations]] - `references` [EXTRACTED]
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - `references` [EXTRACTED]
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - `references` [EXTRACTED]
- [[Module eval (fgeval) evaluator interface, CPU reference backend, certificates]] - `references` [EXTRACTED]
- [[Module feature (fgfeature, new in step 2c) the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph]] - `references` [EXTRACTED]
- [[Module gpu (fggpu, P3) CUDA backend]] - `references` [EXTRACTED]
- [[Module graph (fggraph) nodes, parameters, editing, validation, distance classes, serialization, diff; from step 2c the feature records, the commands and their history]] - `references` [EXTRACTED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [EXTRACTED]
- [[Module mesh (fgmesh, first version in P4) feature-preserving extraction]] - `references` [EXTRACTED]
- [[Module prim (fgprim) one kernel per primitive]] - `references` [EXTRACTED]
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - `references` [EXTRACTED]
- [[Module query (fgquery) probe, closest point, casts, slices, clearance, deviation, mass properties]] - `references` [EXTRACTED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [EXTRACTED]
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - `references` [EXTRACTED]
- [[Module sweep (fgsweep, Phase 2) tool profile, motion, sweep methods]] - `references` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [INFERRED]
- [[Pipeline importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries]] - `references` [INFERRED]
- [[S2 modules and dependency order as in ARCHITECTURE section 2]] - `references` [EXTRACTED]
- [[Test layering which module may include which]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_108