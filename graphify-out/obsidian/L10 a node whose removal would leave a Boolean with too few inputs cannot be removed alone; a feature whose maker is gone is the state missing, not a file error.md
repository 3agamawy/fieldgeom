---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 102"
location: "L192"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_102
---

# L10: a node whose removal would leave a Boolean with too few inputs cannot be removed alone; a feature whose maker is gone is the state "missing", not a file error

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H9 | **A shape file that cannot be read loads as a scene without a field**, as a damaged STEP file does. `fg probe` then ends with code 2, and `fg view` calls it failed and writes no page | One rule for every kind of file: the load succeeds and the diagnostics say what is wrong | Cheap |

Open in VS Code: [docs/DECISIONS.md:192](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:192)
<!-- context:end -->

## Connections
- [[history.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_102