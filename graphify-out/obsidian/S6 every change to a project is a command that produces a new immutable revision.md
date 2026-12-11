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
> | S5 | **The engine and the applications are separate. One facade (`fg::api`) has three faces: C++, Python and an HTTP service. Clients contain no geometry code** | Required by the brief. It keeps the Phase 1 viewer and the Phase 4 applications replaceable front ends of one engine | Expensive once clients exist |

Open in VS Code: [docs/DECISIONS.md:104](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:104)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `semantically_similar_to` [INFERRED]
- [[Edits are commands on the field graph (undo, redo, history)]] - `references` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Community_3