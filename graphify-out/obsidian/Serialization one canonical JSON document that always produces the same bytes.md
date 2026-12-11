---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 197"
location: "L1337"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_197
---

# Serialization: one canonical JSON document that always produces the same bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model
> **12.6 Service interface**
>
> **As built in P4** (`apps/service/service.h` lists every request): models, jobs, probes and clicks as
> planned. Different from the plan below: uploads stay in memory and are never written to disk, progress
> is asked for (`GET /api/v1/state`) instead of streamed, and meshes, cuts and maps travel in one small
> container of plain arrays (`apps/service/pack.h`) instead of glTF. The service listens on 127.0.0.1
> only, makes a new key at each start, and refuses a request without the key, from another origin or
> under another host name. Projects, commands and undo come with the phases that need them.
>
> The service is a thin process around one `Engine`. Its protocol is versioned (`/api/v1/...`) and
> described by a schema file in the repository, from which client code is checked.
>
> | Need | Mechanism |
> |---|---|
> | Open, save, list projects; send a command; undo, redo | HTTP request with a JSON body, JSON answer with the new revision and diagnostics |
> | Upload a CAD file | HTTP upload streamed to disk in chunks, never held in memory whole |
> | Start, poll, cancel a job | HTTP: start returns a job id, cancel is a request on that id |
> | Job progress, "the project changed" | one event stream per client (server-sent events) |
> | Small queries (probe a point, pick along a ray) | HTTP request with a JSON body: batch of points or rays in, samples out |
> | Large results (meshes, slices, heat maps) | binary download by content hash, fetchable in ranges, cacheable by the browser |
>
> Meshes travel as binary glTF with one extra per-vertex attribute holding the patch id, so the
> browser can colour and highlight by face without asking again. Slices travel as raw arrays with a
> small JSON header.
>

Open in VS Code: [docs/ARCHITECTURE.md:1338](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1338)
<!-- context:end -->

## Connections
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - `references` [EXTRACTED]
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `references` [EXTRACTED]
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [EXTRACTED]
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_197