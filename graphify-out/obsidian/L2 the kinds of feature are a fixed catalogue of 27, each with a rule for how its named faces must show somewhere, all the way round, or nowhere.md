---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L184"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L2: the kinds of feature are a fixed catalogue of 27, each with a rule for how its named faces must show: somewhere, all the way round, or nowhere

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H3 | **The reader refuses everything it does not know**: an unknown member, kind, version or unit, a missing or wrongly typed member, a name used twice, an id that points at nothing. Each has its own diagnostic code (`shape.*`), all faults that can be named are reported together, and nothing of a refused file is used | Never fail silently. A file from a later version must not be read as somethin …

Open in VS Code: [docs/DECISIONS.md:184](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:184)
<!-- context:end -->

## Connections
- [[The feature catalogue holes, pockets, slots, steps, bosses, ribs, chamfers, fillets, patterns, shells, drafts, threads and more]] - `references` [EXTRACTED]
- [[feature.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31