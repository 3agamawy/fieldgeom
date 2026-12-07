---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 68"
location: "L172"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_68
---

# H5: a shape file is told by its content (it starts with a brace), not by its name

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H3 | **The reader refuses everything it does not know**: an unknown member, kind, version or unit, a missing or wrongly typed member, a name used twice, an id that points at nothing. Each has its own diagnostic code (`shape.*`), all faults that can be named are reported together, and nothing of a refused file is used | Never fail silently. A file from a later version must not be read as somethin …

Open in VS Code: [docs/DECISIONS.md:172](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:172)
<!-- context:end -->

## Connections
- [[Engineload()]] - `rationale_for` [INFERRED]
- [[looks_like_shape()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Community_68