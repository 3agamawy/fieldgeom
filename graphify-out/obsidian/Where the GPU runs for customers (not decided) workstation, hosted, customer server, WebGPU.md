---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 24"
location: "L1300"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_24
---

# Where the GPU runs for customers (not decided): workstation, hosted, customer server, WebGPU

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.1 Proposed stack and licences
> - npm packages bring dependencies of their own. P4 starts by producing a licence report of the
>   whole tree. Any copyleft or unidentified licence in it stops that adoption until you decide.
> - Considered and set aside: Mongoose, an embedded web server, is licensed under GPL version 2 or a
>   commercial licence, so it is excluded. Alternatives that remain open: Boost.Beast (BSL-1.0),
>   uWebSockets (Apache-2.0), Drogon (MIT) and Crow (BSD-3-Clause) for the server; Babylon.js
>   (Apache-2.0) for rendering; Svelte (MIT) for components; FastAPI (MIT) if the service were
>   written in Python.

Open in VS Code: [docs/ARCHITECTURE.md:1300](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1300)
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

#graphify/concept #graphify/EXTRACTED #community/Community_24