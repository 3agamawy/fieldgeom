---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 36"
location: "L65"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_36
---

# TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | Component | Licence | Planned for | Reaches customers |
> |---|---|---|---|
> | nanobind | BSD-3-Clause | Python bindings, P2 | Yes, compiled into the Python module |
> | NumPy | BSD-style licence text. GitHub does not classify the file because it also lists bundled components | arrays in the Python API, P2 | As a dependency of the Python module |
> | pytest | MIT | Python tests, P2 | No |
> | cpp-httplib | MIT | the service, P4 | Yes |
> | nlohmann/json | MIT | the service and the project file, P4 or earlier | Yes |
> | TypeScript | Apache-2.0 | the browser UI, P4 | No, build tool |
> | Vite | MIT | building the UI, P4 | No, build tool |
> | React | MIT | the browser UI, P4 | Yes |
> | three.js | MIT | 3D rendering in the browser, P4 | Yes |
> | Vitest | MIT | UI tests, P4 | No |
> | Node.js with npm | not checked yet | running the UI build tools, P4. Needs your approval to install | No |
> | OpenVDB with NanoVDB | Apache-2.0 | a candidate only. Compared with a hash grid at gate G1 | Only if chosen |

Open in VS Code: [docs/DECISIONS.md:65](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:65)
<!-- context:end -->

## Connections
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `references` [INFERRED]
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - `references` [EXTRACTED]
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - `references` [INFERRED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36