---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L1271"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU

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

Open in VS Code: [docs/ARCHITECTURE.md:1272](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1272)
<!-- context:end -->

## Connections
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - `semantically_similar_to` [INFERRED]
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - `references` [EXTRACTED]
- [[Consumer cards run float64 at 132 to 164 speed; the H200 runs it at half speed and could run the float64 reference directly]] - `conceptually_related_to` [INFERRED]
- [[GATE 1 stop after P6 for the review of Phase 1]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]
- [[Where customer CAD files are stored in Phase 1 nothing leaves the machine; loopback only, with a random token]] - `references` [EXTRACTED]
- [[Where the GPU runs for customers is not decided]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping