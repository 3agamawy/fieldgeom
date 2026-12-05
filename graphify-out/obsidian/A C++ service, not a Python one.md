---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Web Stack Licences"
location: "L1192"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# A C++ service, not a Python one

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One executable that also serves the UI, with no Python runtime to install at a customer

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.1 Proposed stack and licences
> - Considered and set aside: Mongoose, an embedded web server, is licensed under GPL version 2 or a
>   commercial licence, so it is excluded. Alternatives that remain open: Boost.Beast (BSL-1.0),
>   uWebSockets (Apache-2.0), Drogon (MIT) and Crow (BSD-3-Clause) for the server; Babylon.js
>   (Apache-2.0) for rendering; Svelte (MIT) for components; FastAPI (MIT) if the service were
>   written in Python.

Open in VS Code: [docs/ARCHITECTURE.md:1192](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1192)
<!-- context:end -->

## Connections
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Web_Stack_Licences