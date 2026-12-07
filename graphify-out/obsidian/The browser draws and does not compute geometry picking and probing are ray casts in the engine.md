---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 133"
location: "L1256"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_133
---

# The browser draws and does not compute geometry: picking and probing are ray casts in the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** What the user reads off is the engine's certified answer, at any zoom

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.6 Service interface
> | Need | Mechanism |
> |---|---|
> | Open, save, list projects; send a command; undo, redo | HTTP request with a JSON body, JSON answer with the new revision and diagnostics |
> | Upload a CAD file | HTTP upload streamed to disk in chunks, never held in memory whole |
> | Start, poll, cancel a job | HTTP: start returns a job id, cancel is a request on that id |
> | Job progress, "the project changed" | one event stream per client (server-sent events) |
> | Small queries (probe a point, pick along a ray) | HTTP request with a JSON body: batch of points or rays in, samples out |
> | Large results (meshes, slices, heat maps) | binary download by content hash, fetchable in ranges, cacheable by the browser |

Open in VS Code: [docs/ARCHITECTURE.md:1256](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1256)
<!-- context:end -->

## Connections
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_133