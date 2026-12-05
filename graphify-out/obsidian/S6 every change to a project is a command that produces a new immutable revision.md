---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Modules and Layering"
location: "L84"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Modules_and_Layering
---

# S6: every change to a project is a command that produces a new immutable revision

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** No inverse operations to write; the history is also a script and a recovery journal

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S6 | **Every change to a project is a command that produces a new immutable revision. Undo and redo move between revisions** | No inverse operations to write and get wrong. The history is also a script and a recovery journal | Expensive once commands exist |

Open in VS Code: [docs/DECISIONS.md:84](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:84)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `semantically_similar_to` [INFERRED]
- [[Edits are commands on the field graph (undo, redo, history)]] - `references` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Modules_and_Layering