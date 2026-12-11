---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L1349"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_33
---

# Mass properties as enclosures computed from ranges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.6 Service interface
> | Need | Mechanism |
> |---|---|
> | Open, save, list projects; send a command; undo, redo | HTTP request with a JSON body, JSON answer with the new revision and diagnostics |
> | Upload a CAD file | HTTP upload streamed to disk in chunks, never held in memory whole |
> | Start, poll, cancel a job | HTTP: start returns a job id, cancel is a request on that id |
> | Job progress, "the project changed" | one event stream per client (server-sent events) |
> | Small queries (probe a point, pick along a ray) | HTTP request with a JSON body: batch of points or rays in, samples out |
> | Large results (meshes, slices, heat maps) | binary download by content hash, fetchable in ranges, cacheable by the browser |

Open in VS Code: [docs/ARCHITECTURE.md:1350](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1350)
<!-- context:end -->

## Connections
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - `references` [EXTRACTED]
- [[Saye 2015 High-Order Quadrature for Implicitly Defined Surfaces and Volumes]] - `cites` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_33