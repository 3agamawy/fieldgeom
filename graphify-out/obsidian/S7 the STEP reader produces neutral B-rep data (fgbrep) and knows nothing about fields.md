---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L85"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A second CAD format is a second importer; the reader can be tested without the kernel

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S6 | **Every change to a project is a command that produces a new immutable revision. Undo and redo move between revisions** | No inverse operations to write and get wrong. The history is also a script and a recovery journal | Expensive once commands exist |

Open in VS Code: [docs/DECISIONS.md:88](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:88)
<!-- context:end -->

## Connections
- [[Model]] - `rationale_for` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Reader]] - `rationale_for` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Product_Readiness_and_Identity