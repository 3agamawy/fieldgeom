---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L1242"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.1 Proposed stack and licences
> | Dependency | Role | Licence | Reaches customers |
> |---|---|---|---|
> | cpp-httplib | HTTP server inside `fg_service` | MIT | yes, compiled in |
> | nlohmann/json | JSON for the protocol and the project file | MIT | yes, compiled in |
> | TypeScript | language of the browser UI | Apache-2.0 | no, build tool |
> | Vite | builds and bundles the UI | MIT | no, build tool |
> | React | UI components (tree, panels, lists) | MIT | yes |
> | three.js | 3D rendering in the browser (WebGL 2 now, its WebGPU renderer later) | MIT | yes |
> | meshoptimizer (optional) | compressing meshes for transfer | MIT | yes, if used |
> | Vitest | UI unit tests | MIT | no |
> | Playwright (optional) | end-to-end tests in a real browser | Apache-2.0 | no |
> | Node.js with npm | runs the build tools | not checked yet | no, build tool. Needs your approval to install, asked at P4 |

Open in VS Code: [docs/ARCHITECTURE.md:1243](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1243)
<!-- context:end -->

## Connections
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping