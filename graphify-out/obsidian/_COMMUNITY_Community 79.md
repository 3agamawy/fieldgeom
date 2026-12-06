---
type: community
members: 31
---

# Community 79

**Members:** 31 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Client bindings (Python fieldgeom, P2) nanobind wrappers over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client cli (fg executable, P1)]] - concept - docs/ARCHITECTURE.md
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - concept - docs/ARCHITECTURE.md
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - concept - docs/ARCHITECTURE.md
- [[Module brep (fgbrep) neutral B-rep data, topology validation, the face-set kernel]] - concept - docs/ARCHITECTURE.md
- [[Module cache (fgcache) spatial index interface and implementations]] - concept - docs/ARCHITECTURE.md
- [[Module compile (fgcompile) lowering a graph to a program (tape)]] - concept - docs/ARCHITECTURE.md
- [[Module core (fg) vectors, transforms, Interval, ids, diagnostics, job context]] - concept - docs/ARCHITECTURE.md
- [[Module eval (fgeval) evaluator interface, CPU reference backend, certificates]] - concept - docs/ARCHITECTURE.md
- [[Module gpu (fggpu, P3) CUDA backend]] - concept - docs/ARCHITECTURE.md
- [[Module graph (fggraph) nodes, parameters, editing, validation, distance classes, serialization, diff]] - concept - docs/ARCHITECTURE.md
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - concept - docs/ARCHITECTURE.md
- [[Module mesh (fgmesh, first version in P4) feature-preserving extraction]] - concept - docs/ARCHITECTURE.md
- [[Module prim (fgprim) one kernel per primitive]] - concept - docs/ARCHITECTURE.md
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - concept - docs/ARCHITECTURE.md
- [[Module query (fgquery) probe, closest point, casts, slices, clearance, deviation, mass properties]] - concept - docs/ARCHITECTURE.md
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - rationale - docs/ARCHITECTURE.md
- [[Module step (fgstep, P1) ISO 10303-21 parser, entity mapping, units, assembly tree]] - concept - docs/ARCHITECTURE.md
- [[Module sweep (fgsweep, Phase 2) tool profile, motion, sweep methods]] - concept - docs/ARCHITECTURE.md
- [[P1.0 verify the public format sources and sample terms (entity table 135 entities, no mismatch)]] - concept - docs/TASKS.md
- [[P1.12 real files (37 public files and two of the user's)]] - concept - docs/TASKS.md
- [[P1.1 core additions, B-rep data model, byte sources]] - concept - docs/TASKS.md
- [[P1.2 exchange-file parser, tests first]] - concept - docs/TASKS.md
- [[P1.3 damaged-input and random-corruption tests]] - concept - docs/TASKS.md
- [[P1.4 test-file generator and the 38 generated models]] - concept - docs/TASKS.md
- [[P1.5 units and contexts]] - concept - docs/TASKS.md
- [[P1.7 validation and measured tolerance]] - concept - docs/TASKS.md
- [[P1.8 assemblies]] - concept - docs/TASKS.md
- [[P1 STEP reader (own, read-only)]] - concept - docs/PROJECT_BRIEF.md
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - rationale - docs/DECISIONS.md
- [[Test layering which module may include which]] - concept - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_79
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 7 edges to [[_COMMUNITY_Core Headers and Tests]]
- 4 edges to [[_COMMUNITY_Community 10]]
- 3 edges to [[_COMMUNITY_Community 141]]
- 3 edges to [[_COMMUNITY_Community 88]]
- 3 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 3 edges to [[_COMMUNITY_Community 33]]
- 2 edges to [[_COMMUNITY_Community 30]]
- 2 edges to [[_COMMUNITY_Community 40]]
- 2 edges to [[_COMMUNITY_Community 157]]
- 2 edges to [[_COMMUNITY_Community 60]]
- 2 edges to [[_COMMUNITY_Community 124]]
- 2 edges to [[_COMMUNITY_Community 127]]
- 2 edges to [[_COMMUNITY_Community 5]]
- 2 edges to [[_COMMUNITY_Community 51]]
- 2 edges to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Community 99]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Community 153]]
- 1 edge to [[_COMMUNITY_Fixture Shell Emission]]
- 1 edge to [[_COMMUNITY_Community 23]]
- 1 edge to [[_COMMUNITY_CAM, CMM and Queries]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Community 7]]
- 1 edge to [[_COMMUNITY_Job Context]]

## Top bridge nodes
- [[P1 STEP reader (own, read-only)]] - degree 29, connects to 12 communities
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - degree 25, connects to 3 communities
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - degree 10, connects to 3 communities
- [[P1.1 core additions, B-rep data model, byte sources]] - degree 4, connects to 3 communities
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - degree 4, connects to 3 communities