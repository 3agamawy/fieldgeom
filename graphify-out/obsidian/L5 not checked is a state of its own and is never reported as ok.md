---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Fixture Solid Builders"
location: "L187"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
---

# L5: "not checked" is a state of its own and is never reported as ok

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The feature layer, as built in step 2c
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | L5 | **"Not checked" is a state of its own and is never reported as ok**: a ring asked of an imported or a flat face, a face that lies exactly in another face, a required face that has no name, a pattern that does not say what it repeats | Never fail silently: what was not looked at is said | Cheap |

Open in VS Code: [docs/DECISIONS.md:187](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:187)
<!-- context:end -->

## Connections
- [[featurecheck.cpp]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Fixture_Solid_Builders