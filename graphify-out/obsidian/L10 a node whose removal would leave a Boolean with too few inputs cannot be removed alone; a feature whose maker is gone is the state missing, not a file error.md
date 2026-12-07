---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 123"
location: "L192"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_123
---

# L10: a node whose removal would leave a Boolean with too few inputs cannot be removed alone; a feature whose maker is gone is the state "missing", not a file error

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L2 | **The kinds of feature are a fixed catalogue of 27**, and each says how its named faces must show on the finished part: somewhere, all the way round its axis, or nowhere (an opening). A kind that is not in the catalogue is refused. `base` and `other` are for what is no standard feature | A state can only be worked out against a stated rule. A new kind is one more line | Cheap |

Open in VS Code: [docs/DECISIONS.md:192](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:192)
<!-- context:end -->

## Connections
- [[history.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_123