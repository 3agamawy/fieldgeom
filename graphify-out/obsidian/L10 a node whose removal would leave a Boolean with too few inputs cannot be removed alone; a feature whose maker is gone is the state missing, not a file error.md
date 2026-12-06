---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 121"
location: "L190"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_121
---

# L10: a node whose removal would leave a Boolean with too few inputs cannot be removed alone; a feature whose maker is gone is the state "missing", not a file error

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L10 | **A node whose removal would leave a Boolean with too few inputs cannot be removed alone.** A feature whose maker or face node is gone is not an error in a file: it is the state "missing" | The graph's rules are not relaxed for the feature layer. A file must be able to hold a model that waits for a repair | Cheap |

Open in VS Code: [docs/DECISIONS.md:190](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:190)
<!-- context:end -->

## Connections
- [[history.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_121