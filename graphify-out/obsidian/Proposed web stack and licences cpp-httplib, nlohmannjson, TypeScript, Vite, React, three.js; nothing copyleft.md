---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Web Stack Licences"
location: "L1158"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Web_Stack_Licences
---

# Proposed web stack and licences: cpp-httplib, nlohmann/json, TypeScript, Vite, React, three.js; nothing copyleft

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 1. The design in one page
> 13. **Web stack:** a small C++ service in front of the engine, and a browser UI in TypeScript with
>     React and three.js. All proposed dependencies are permissively licensed (section 13).

Open in VS Code: [docs/ARCHITECTURE.md:78](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:78)
<!-- context:end -->

## Connections
- [[A C++ service, not a Python one]] - `references` [EXTRACTED]
- [[B2 Node.js with npm install, before P4]] - `references` [INFERRED]
- [[Local service plus browser UI as the default, to confirm or counter in ARCHITECTURE]] - `conceptually_related_to` [INFERRED]
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - `references` [INFERRED]
- [[Server-sent events, not WebSockets]] - `references` [EXTRACTED]
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - `semantically_similar_to` [INFERRED]
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - `references` [INFERRED]
- [[cpp-httplib (MIT, planned for the service in P4)]] - `references` [INFERRED]
- [[nlohmannjson (MIT, planned for the service and the project file)]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Web_Stack_Licences