---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 327"
location: "L217"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_327
---

# E15: the test on real files counts why every face is not evaluated by preparing each solid once more with room for all the words

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to undo |
> |---|---|---|---|
> | L2 | **The kinds of feature are a fixed catalogue of 27**, and each says how its named faces must show on the finished part: somewhere, all the way round its axis, or nowhere (an opening). A kind that is not in the catalogue is refused. `base` and `other` are for what is no standard feature | A state can only be worked out against a stated rule. A new kind is one more line | Cheap |

Open in VS Code: [docs/DECISIONS.md:217](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:217)
<!-- context:end -->

## Connections
- [[P2 criterion 33, real files 0 sign disagreements, every fully certified file still is, no face left out only because of an edge of these kinds]] - `references` [EXTRACTED]
- [[Why the remaining faces are not evaluated 8,312 for their surface kind, 49 for an open boundary, 6 for a hyperbola that is all but two lines, 2 for an edge without a curve; none only for a B-_707224ab]] - `references` [EXTRACTED]
- [[real_files_test.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_327