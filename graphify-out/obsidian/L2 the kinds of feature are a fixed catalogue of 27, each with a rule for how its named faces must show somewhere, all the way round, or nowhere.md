---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 40"
location: "L184"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_40
---

# L2: the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show: somewhere, all the way round, or nowhere

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H9 | **A shape file that cannot be read loads as a scene without a field**, as a damaged STEP file does. `fg probe` then ends with code 2, and `fg view` calls it failed and writes no page | One rule for every kind of file: the load succeeds and the diagnostics say what is wrong | Cheap |

Open in VS Code: [docs/DECISIONS.md:184](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:184)
<!-- context:end -->

## Connections
- [[The feature catalogue holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_40