---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 36"
location: "L45"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_36
---

# T11: web stack for P4: a C++ service with cpp-httplib and nlohmann/json, server-sent events, TypeScript with React, three.js and Vite

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** One executable that also serves the UI, permissive licences throughout

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T5 | **Benchmarks: in-house harness, JSON output** | The brief requires accuracy to be reported with speed and comparisons at equal accuracy. A result record therefore needs error and bound fields, and memory, which general harnesses do not carry | Cheap |

Open in VS Code: [docs/DECISIONS.md:45](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:45)
<!-- context:end -->

## Connections
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - `conceptually_related_to` [INFERRED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `semantically_similar_to` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - `references` [EXTRACTED]
- [[cpp-httplib (MIT, planned for the service in P4)]] - `references` [EXTRACTED]
- [[nlohmannjson (MIT, planned for the service and the project file)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_36