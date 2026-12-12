---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L1404"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_33
---

# As built in step 2b: the canonical JSON document is the shape file; diff and the store for imported data are not built yet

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

Open in VS Code: [docs/ARCHITECTURE.md:1404](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1404)
<!-- context:end -->

## Connections
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[Shape]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_33