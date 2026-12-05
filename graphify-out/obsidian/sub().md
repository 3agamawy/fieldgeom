---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# sub()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:30](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:30)

```python
def sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])
```
<!-- context:end -->

## Connections
- [[dot-seg()]] - `calls` [EXTRACTED]
- [[box_void_solid()]] - `calls` [EXTRACTED]
- [[bracket_solid()]] - `calls` [EXTRACTED]
- [[check_solid()]] - `calls` [EXTRACTED]
- [[curve_param()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[make_frame()]] - `calls` [EXTRACTED]
- [[point_line_distance()]] - `calls` [EXTRACTED]
- [[sphere_solid()]] - `calls` [EXTRACTED]
- [[surf_project()]] - `calls` [EXTRACTED]
- [[tw()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry