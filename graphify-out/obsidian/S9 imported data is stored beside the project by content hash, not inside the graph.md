---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 3"
location: "L88"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_3
---

# S9: imported data is stored beside the project by content hash, not inside the graph

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Structure
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | S3 | **The graph is an immutable value. An edit returns a new version** | No hidden state, safe to share across threads, old versions stay valid for diff and undo | Moderate |

Open in VS Code: [docs/DECISIONS.md:88](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:88)
<!-- context:end -->

## Connections
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `semantically_similar_to` [INFERRED]
- [[Structure decisions (S1 to S9)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3