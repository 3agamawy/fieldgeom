---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L1138"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Service interface (section 12.6): versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model
> **12.6 Service interface**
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

Open in VS Code: [docs/ARCHITECTURE.md:1138](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1138)
<!-- context:end -->

## Connections
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - `references` [INFERRED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity