---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Modules and Layering"
location: "L81"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Modules_and_Layering
---

# S3: the graph is an immutable value; an edit returns a new version

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** No hidden state, safe across threads, old versions stay valid for diff and undo

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S3 | **The graph is an immutable value. An edit returns a new version** | No hidden state, safe to share across threads, old versions stay valid for diff and undo | Moderate |

Open in VS Code: [docs/DECISIONS.md:81](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:81)
<!-- context:end -->

## Connections
- [[Edits are commands on the field graph (undo, redo, history)]] - `conceptually_related_to` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Modules_and_Layering