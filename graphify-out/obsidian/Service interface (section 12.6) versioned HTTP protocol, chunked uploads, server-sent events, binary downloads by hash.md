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

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.1 Proposed stack and licences
> - **A C++ service, not a Python one.** The engine and its facade are C++. A small C++ server keeps
>   the application to one executable that also serves the UI's files, with no Python runtime to
>   install at a customer. cpp-httplib is a single header with blocking sockets and a thread pool,
>   which is enough for one user on one machine. Its README documents streamed request bodies and
>   chunked responses and links a server-sent-events example. P4 begins by confirming it on the
>   three things the protocol needs (streamed uploads, ranged downloads, the event stream). If it
>   falls short, or when many users share one server, the transport is replaced behind the same
>   protocol. The alternative, a Python service on the nanobind bindings, is faster to write and
>   heavier to ship. Changing later costs a rewrite of a thin layer, not of the protocol.
> - **Server-sent events, not WebSockets.** Progress flows one way, from server to browser. Commands
>   and cancellation are ordinary requests. One fewer protocol to secure and to proxy.
> - **three.js** is the most widely used rendering library for CAD-like viewers and stays out of the
>   way. **React** is proposed because the Phase 4 product has a great deal of interface state
>   (feature tree, operation list, tool library, property panels) and the largest pool of people
>   who know it.

Open in VS Code: [docs/ARCHITECTURE.md:1204](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1204)
<!-- context:end -->

## Connections
- [[Client service (fg_service executable, P4) HTTP and event stream over the facade]] - `references` [INFERRED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity