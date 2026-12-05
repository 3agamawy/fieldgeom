---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Modules and Layering"
location: "L80"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Modules_and_Layering
---

# S2: modules and dependency order as in ARCHITECTURE section 2

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Keeps the graph free of evaluation code and the cache, sweep method and backend replaceable

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S2 | **Modules and dependency order as in `ARCHITECTURE.md` section 2** | Keeps the model (graph) free of evaluation code and keeps the cache, sweep method and backend replaceable, as the brief requires | Expensive once M2 exists |

Open in VS Code: [docs/DECISIONS.md:80](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:80)
<!-- context:end -->

## Connections
- [[Layers and modules (kernel, import, product, client) and their dependency order]] - `references` [EXTRACTED]
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `semantically_similar_to` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Modules_and_Layering