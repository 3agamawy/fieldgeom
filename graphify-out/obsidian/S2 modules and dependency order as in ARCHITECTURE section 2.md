---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L81"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_3
---

# S2: modules and dependency order as in ARCHITECTURE section 2

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Keeps the graph free of evaluation code and the cache, sweep method and backend replaceable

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

Open in VS Code: [docs/DECISIONS.md:81](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:81)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `semantically_similar_to` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3