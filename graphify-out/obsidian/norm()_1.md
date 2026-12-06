---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:54](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:54)

```python
def norm(a):
    return math.sqrt(dot(a, a))
```
<!-- context:end -->

## Connections
- [[check_solid()]] - `calls` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[make_frame()]] - `calls` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[point_line_distance()]] - `calls` [EXTRACTED]
- [[surf_project()]] - `calls` [EXTRACTED]
- [[tw()]] - `calls` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry