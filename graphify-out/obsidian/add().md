---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:26](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:26)

```python
# ------------------------------------------------------------------------------- vectors, frames
def add(a, b):
    return (a[0] + b[0], a[1] + b[1], a[2] + b[2])
```
<!-- context:end -->

## Connections
- [[box_void_solid()]] - `calls` [EXTRACTED]
- [[bspline_surface()]] - `calls` [EXTRACTED]
- [[check_solid()]] - `calls` [EXTRACTED]
- [[cone_apex_solid()]] - `calls` [EXTRACTED]
- [[cone_bare_apex_solid()]] - `calls` [EXTRACTED]
- [[curve_point()]] - `calls` [EXTRACTED]
- [[curve_tangent()]] - `calls` [EXTRACTED]
- [[cut_cylinder_solid()]] - `calls` [EXTRACTED]
- [[cylinder_solid()]] - `calls` [EXTRACTED]
- [[frustum_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[sphere_cap_solid()]] - `calls` [EXTRACTED]
- [[sphere_solid()]] - `calls` [EXTRACTED]
- [[surf_project()]] - `calls` [EXTRACTED]
- [[torus_solid()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry