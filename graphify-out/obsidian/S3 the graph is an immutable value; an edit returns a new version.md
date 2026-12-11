---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L82"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_3
---

# S3: the graph is an immutable value; an edit returns a new version

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** No hidden state, safe across threads, old versions stay valid for diff and undo

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S2 | **Modules and dependency order as in `ARCHITECTURE.md` section 2** | Keeps the model (graph) free of evaluation code and keeps the cache, sweep method and backend replaceable, as the brief requires | Expensive once M2 exists |

Open in VS Code: [docs/DECISIONS.md:101](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:101)
<!-- context:end -->

## Connections
- [[Edits are commands on the field graph (undo, redo, history)]] - `conceptually_related_to` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_3