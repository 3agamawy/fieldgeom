---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 36"
location: "L73"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_36
---

# Mongoose was checked and excluded (GPL version 2 or commercial)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | Component | Licence | Planned for | Reaches customers |
> |---|---|---|---|
> | nanobind | BSD-3-Clause | Python bindings, P2 | Yes, compiled into the Python module |
> | NumPy | BSD-style licence text. GitHub does not classify the file because it also lists bundled components | arrays in the Python API, P2 | As a dependency of the Python module |
> | pytest | MIT | Python tests, P2 | No |
> | cpp-httplib 0.67.0 | MIT | in use since P4: the service | Yes |
> | TypeScript 7.0.2 | Apache-2.0 | in use since P4: the browser UI | No, build tool |
> | esbuild 0.28.2 | MIT | in use since P4: bundling the UI | No, build tool |
> | React 19.3.1 (with react-dom and scheduler) | MIT | in use since P4: the browser UI | Yes |
> | three.js 0.187.0 | MIT | in use since P4: 3D rendering in the browser | Yes |
> | Node.js 26.14.0 with npm | MIT. Two setup scripts of its ICU part mention the GPL, with an exception for such use | in use since P4: running the UI build tools and tests | No |
> | OpenVDB with NanoVDB | Apache-2.0 | a candidate only. Compared with a hash grid at gate G1 | Only if chosen |

Open in VS Code: [docs/DECISIONS.md:73](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:73)
<!-- context:end -->

## Connections
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - `references` [INFERRED]
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - `conceptually_related_to` [INFERRED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_36