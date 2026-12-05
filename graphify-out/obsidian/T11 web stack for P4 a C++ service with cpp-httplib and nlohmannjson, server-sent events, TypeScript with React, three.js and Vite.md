---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Web Stack Licences"
location: "L44"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# T11: web stack for P4: a C++ service with cpp-httplib and nlohmann/json, server-sent events, TypeScript with React, three.js and Vite

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One executable that also serves the UI, permissive licences throughout

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T11 | **Web stack, adopted when P4 starts: a C++ service with cpp-httplib and nlohmann/json, server-sent events for progress, and a browser UI in TypeScript with React, three.js and Vite** | One executable that also serves the UI, no Python runtime at a customer, permissive licences throughout. Reasons and alternatives are in `ARCHITECTURE.md` section 13.1 | Moderate. The protocol is the contrac …

Open in VS Code: [docs/DECISIONS.md:44](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:44)
<!-- context:end -->

## Connections
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - `conceptually_related_to` [INFERRED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `semantically_similar_to` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - `references` [EXTRACTED]
- [[cpp-httplib (MIT, planned for the service in P4)]] - `references` [EXTRACTED]
- [[nlohmannjson (MIT, planned for the service and the project file)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Web_Stack_Licences