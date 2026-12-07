---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 36"
location: "L48"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_36
---

# Third-party components in use and planned, with their licences

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T9 | **Dependencies are declared in CMake and pinned by content hash. Nothing third-party is copied into the repository** | Keeps licences and versions explicit and honours the brief's rule about third-party code | Cheap |

Open in VS Code: [docs/DECISIONS.md:48](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:48)
<!-- context:end -->

## Connections
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - `references` [EXTRACTED]
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - `references` [EXTRACTED]
- [[OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)]] - `references` [EXTRACTED]
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - `references` [EXTRACTED]
- [[cpp-httplib (MIT, planned for the service in P4)]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - `references` [EXTRACTED]
- [[nlohmannjson (MIT, planned for the service and the project file)]] - `references` [EXTRACTED]
- [[pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36