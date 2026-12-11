---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 225"
location: "L186"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_225
---

# L4: a face is looked at by sampling the field (20,000 seeded points per primitive, 72 sectors of 5 degrees); an opening narrower than 10 degrees can be missed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H5 | **A shape file is told by its content** (its first character that is not white space is `{`), not by its name | An upload can have any name. A STEP file never starts that way | Cheap |

Open in VS Code: [docs/DECISIONS.md:186](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:186)
<!-- context:end -->

## Connections
- [[A narrow break-out can be missed holes of 30.01 and 30.05 mm in the 30 mm block are called ok, 30.2 mm is reported as changed]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Community_225