---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Modules and Layering"
location: "L85"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Modules_and_Layering
---

# S7: the STEP reader produces neutral B-rep data (fg::brep) and knows nothing about fields

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A second CAD format is a second importer; the reader can be tested without the kernel

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S7 | **The STEP reader produces neutral B-rep data (`fg::brep`) and knows nothing about fields. The kernel knows nothing about STEP** | A second CAD format is a second importer. The reader can be tested without the kernel | Moderate |

Open in VS Code: [docs/DECISIONS.md:85](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:85)
<!-- context:end -->

## Connections
- [[Model]] - `rationale_for` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Reader]] - `rationale_for` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Modules_and_Layering