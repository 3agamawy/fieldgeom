---
type: community
members: 28
---

# Community 60

**Members:** 28 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[B2 Node.js with npm install, before P4]] - concept - docs/OPEN_QUESTIONS.md
- [[Client bindings (Python fieldgeom, P2) nanobind wrappers over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client cli (fg executable, P1)]] - concept - docs/ARCHITECTURE.md
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client web (TypeScript browser UI, P4) uses the service protocol only]] - concept - docs/ARCHITECTURE.md
- [[Deferred until the user says go P4, P5, P6 and the Python bindings]] - concept - docs/COST_PLAN.md
- [[L15 a new module, feature (fgfeature), above eval and beside query in the layering]] - rationale - docs/DECISIONS.md
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - concept - docs/ARCHITECTURE.md
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - concept - docs/ARCHITECTURE.md
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - concept - docs/ARCHITECTURE.md
- [[Module cache (fgcache) spatial index interface and implementations]] - concept - docs/ARCHITECTURE.md
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - concept - docs/ARCHITECTURE.md
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - concept - docs/ARCHITECTURE.md
- [[Module eval (fgeval) evaluator interface, CPU reference backend, certificates]] - concept - docs/ARCHITECTURE.md
- [[Module feature (fgfeature, new in step 2c) the state of every feature and the coverage of the surfaces, worked out from the field; the feature records themselves are in graph]] - concept - docs/ARCHITECTURE.md
- [[Module gpu (fggpu, P3) CUDA backend]] - concept - docs/ARCHITECTURE.md
- [[Module graph (fggraph) nodes, parameters, editing, validation, distance classes, serialization, diff; from step 2c the feature records, the commands and their history]] - concept - docs/ARCHITECTURE.md
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - concept - docs/ARCHITECTURE.md
- [[Module mesh (fgmesh, first version in P4) feature-preserving extraction]] - concept - docs/ARCHITECTURE.md
- [[Module prim (fgprim) one kernel per primitive]] - concept - docs/ARCHITECTURE.md
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - concept - docs/ARCHITECTURE.md
- [[Module query (fgquery) probe, closest point, casts, slices, clearance, deviation, mass properties]] - concept - docs/ARCHITECTURE.md
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - concept - docs/ARCHITECTURE.md
- [[Module sweep (fgsweep, Phase 2) tool profile, motion, sweep methods]] - concept - docs/ARCHITECTURE.md
- [[Node.js and npm are not installed; needed for P4]] - concept - docs/ENVIRONMENT.md
- [[P4 as drafted orbit view of GPU meshes, sections, click-to-probe, error-bound heat map, deviation against an uploaded STL, a runbook]] - concept - docs/archive/PROJECT_BRIEF_v2_step_first_draft.md
- [[P4 upload and viewer, the first client of the engine API]] - concept - docs/PROJECT_BRIEF.md
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - concept - docs/ARCHITECTURE.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_60
SORT file.name ASC
```

## Connections to other communities
- 15 edges to [[_COMMUNITY_Explainer Pages]]
- 6 edges to [[_COMMUNITY_Community 82]]
- 5 edges to [[_COMMUNITY_Community 11]]
- 5 edges to [[_COMMUNITY_Community 96]]
- 4 edges to [[_COMMUNITY_Community 36]]
- 3 edges to [[_COMMUNITY_Community 87]]
- 3 edges to [[_COMMUNITY_Community 24]]
- 3 edges to [[_COMMUNITY_Community 28]]
- 3 edges to [[_COMMUNITY_Community 46]]
- 3 edges to [[_COMMUNITY_Byte Sources]]
- 2 edges to [[_COMMUNITY_Community 40]]
- 2 edges to [[_COMMUNITY_Expected Edge Data]]
- 2 edges to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Exchange-File Records]]
- 1 edge to [[_COMMUNITY_Community 168]]
- 1 edge to [[_COMMUNITY_Community 2]]
- 1 edge to [[_COMMUNITY_Community 26]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Community 83]]

## Top bridge nodes
- [[P4 upload and viewer, the first client of the engine API]] - degree 23, connects to 9 communities
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - degree 26, connects to 3 communities
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - degree 10, connects to 3 communities
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - degree 7, connects to 3 communities
- [[Client cli (fg executable, P1)]] - degree 5, connects to 3 communities