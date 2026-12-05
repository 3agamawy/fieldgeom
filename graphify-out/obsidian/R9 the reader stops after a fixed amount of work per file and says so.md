---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Exchange-File Parser"
location: "L134"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Exchange-File_Parser
---

# R9: the reader stops after a fixed amount of work per file and says so

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A small hostile file can otherwise ask for unbounded work

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Reader, report and view, as built in P1
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | R9 | **The reader stops after a fixed amount of work per file and says so** | A small hostile file can otherwise ask for unbounded work (one face repeated a million times) | Cheap |

Open in VS Code: [docs/DECISIONS.md:134](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:134)
<!-- context:end -->

## Connections
- [[ImportOptions]] - `rationale_for` [INFERRED]
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - `references` [EXTRACTED]
- [[The file is untrusted input diagnostics, never a crash, a hang or unbounded memory]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Exchange-File_Parser