---
type: community
members: 63
---

# Community 18

**Members:** 63 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Accounting]] - code - include/fieldgeom/io/importer.h
- [[CensusEntry]] - code - include/fieldgeom/io/importer.h
- [[Client bindings (Python fieldgeom, P2) nanobind wrappers over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client cli (fg executable, P1)]] - concept - docs/ARCHITECTURE.md
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - concept - docs/ARCHITECTURE.md
- [[Client web (TypeScript browser UI, P4) uses the service protocol only]] - concept - docs/ARCHITECTURE.md
- [[Deferred_1]] - code - include/fieldgeom/io/importer.h
- [[Ignored_4]] - code - include/fieldgeom/io/importer.h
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
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - rationale - docs/ARCHITECTURE.md
- [[Never fail silently unsupported or malformed STEP entities are reported in the API and UI]] - rationale - docs/PROJECT_BRIEF.md
- [[Not converted deferred, unsupported and unknown entity types, each with its count]] - concept - apps/fg/view_page.html
- [[P1 criterion 7 nothing skipped silently (instances = used + ignored + reported)]] - concept - docs/specs/P1.md
- [[P1.12 real files (37 public files and two of the user's)]] - concept - docs/TASKS.md
- [[P1.2 exchange-file parser, tests first]] - concept - docs/TASKS.md
- [[P1.3 damaged-input and random-corruption tests]] - concept - docs/TASKS.md
- [[P1.4 test-file generator and the 38 generated models]] - concept - docs/TASKS.md
- [[P1.5 units and contexts]] - concept - docs/TASKS.md
- [[P1.7 validation and measured tolerance]] - concept - docs/TASKS.md
- [[P1.8 assemblies]] - concept - docs/TASKS.md
- [[P1.9 census, accounting, diagnostics]] - concept - docs/TASKS.md
- [[P1 STEP reader (own, read-only)]] - concept - docs/PROJECT_BRIEF.md
- [[Pipeline importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries]] - concept - docs/ARCHITECTURE.md
- [[Read]] - code - include/fieldgeom/io/importer.h
- [[S1 the project lives in its own folder fieldgeom with namespace fg]] - rationale - docs/DECISIONS.md
- [[S2 modules and dependency order as in ARCHITECTURE section 2]] - rationale - docs/DECISIONS.md
- [[S4 line endings are LF, enforced by .gitattributes]] - rationale - docs/DECISIONS.md
- [[S7 the STEP reader produces neutral B-rep data (fgbrep) and knows nothing about fields]] - rationale - docs/DECISIONS.md
- [[S8 an importer cannot skip an entity silently used + ignored + reported must add up]] - rationale - docs/DECISIONS.md
- [[Structure decisions (S1 to S9)]] - concept - docs/DECISIONS.md
- [[Test layering which module may include which]] - concept - tests/CMakeLists.txt
- [[Treatment]] - code - include/fieldgeom/io/importer.h
- [[Units millimetres internally, STEP units converted on import]] - rationale - docs/PROJECT_BRIEF.md
- [[Unknown_2]] - code - include/fieldgeom/io/importer.h
- [[Unsupported_2]] - code - include/fieldgeom/io/importer.h
- [[count]] - code - include/fieldgeom/io/importer.h
- [[ignored_2]] - code - include/fieldgeom/io/importer.h
- [[ignored_3]] - code - include/fieldgeom/io/importer.h
- [[instances_1]] - code - include/fieldgeom/io/importer.h
- [[kind_2]] - code - include/fieldgeom/io/importer.h
- [[reported_1]] - code - include/fieldgeom/io/importer.h
- [[reported_2]] - code - include/fieldgeom/io/importer.h
- [[treatment_1]] - code - include/fieldgeom/io/importer.h
- [[type]] - code - include/fieldgeom/io/importer.h
- [[uint64_t_3]] - code
- [[used_1]] - code - include/fieldgeom/io/importer.h
- [[used_2]] - code - include/fieldgeom/io/importer.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_18
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_Core Headers and Tests]]
- 13 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 6 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 5 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 4 edges to [[_COMMUNITY_Topology Reader]]
- 3 edges to [[_COMMUNITY_Inspect Report Writer]]
- 3 edges to [[_COMMUNITY_Topology Checks]]
- 3 edges to [[_COMMUNITY_Engine Facade]]
- 3 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 3 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 3 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 2 edges to [[_COMMUNITY_Community 10]]
- 2 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 2 edges to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Community 123]]
- 1 edge to [[_COMMUNITY_Part Record]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 132]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Fuzz Test]]
- 1 edge to [[_COMMUNITY_Units Reader]]
- 1 edge to [[_COMMUNITY_Fixture Generator Geometry]]
- 1 edge to [[_COMMUNITY_Community 121]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Reading List Papers]]
- 1 edge to [[_COMMUNITY_EXPRESS Attribute Tool]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Community 61]]

## Top bridge nodes
- [[P1 STEP reader (own, read-only)]] - degree 29, connects to 11 communities
- [[CensusEntry]] - degree 14, connects to 3 communities
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - degree 25, connects to 2 communities
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - degree 10, connects to 2 communities
- [[Structure decisions (S1 to S9)]] - degree 10, connects to 2 communities