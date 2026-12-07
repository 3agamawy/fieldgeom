---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L85"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_3
---

# S6: every change to a project is a command that produces a new immutable revision

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** No inverse operations to write; the history is also a script and a recovery journal

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S1 | **The project lives in its own folder, `fieldgeom`, with namespace `fg`** | The session started in your home folder. A repository there would have captured unrelated files. You confirmed the names (U2) | Cheap now, grows with every file |

Open in VS Code: [docs/DECISIONS.md:85](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:85)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `semantically_similar_to` [INFERRED]
- [[Edits are commands on the field graph (undo, redo, history)]] - `references` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Community_3