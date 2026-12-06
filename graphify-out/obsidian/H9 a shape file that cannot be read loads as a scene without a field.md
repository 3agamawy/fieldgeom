---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "View Page Builder"
location: "L175"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/View_Page_Builder
---

# H9: a shape file that cannot be read loads as a scene without a field

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › The shape file, as built in step 2b
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | H9 | **A shape file that cannot be read loads as a scene without a field**, as a damaged STEP file does. `fg probe` then ends with code 2, and `fg view` calls it failed and writes no page | One rule for every kind of file: the load succeeds and the diagnostics say what is wrong | Cheap |

Open in VS Code: [docs/DECISIONS.md:175](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:175)
<!-- context:end -->

## Connections
- [[shape_scene()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/View_Page_Builder