---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 31"
location: "L186"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_31
---

# L4: a face is looked at by sampling the field (20,000 seeded points per primitive, 72 sectors of 5 degrees); an opening narrower than 10 degrees can be missed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H3 | **The reader refuses everything it does not know**: an unknown member, kind, version or unit, a missing or wrongly typed member, a name used twice, an id that points at nothing. Each has its own diagnostic code (`shape.*`), all faults that can be named are reported together, and nothing of a refused file is used | Never fail silently. A file from a later version must not be read as somethin …

Open in VS Code: [docs/DECISIONS.md:186](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:186)
<!-- context:end -->

## Connections
- [[A narrow break-out can be missed holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_31