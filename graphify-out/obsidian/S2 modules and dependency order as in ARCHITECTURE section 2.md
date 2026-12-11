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
> | NumPy | BSD-style licence text. GitHub does not classify the file because it also lists bundled components | arrays in the Python API, P2 | As a dependency of the Python module |

Open in VS Code: [docs/DECISIONS.md:81](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:81)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `semantically_similar_to` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3