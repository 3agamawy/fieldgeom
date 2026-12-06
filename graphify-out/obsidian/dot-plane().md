---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L320"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_23
---

# .plane()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:320](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:320)

```python
    def plane(self, o, n, ref):
        return self._s(Geo('plane', o, n, ref))
```
<!-- context:end -->

## Connections
- [[dot-_s()]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[Solid_2]] - `method` [EXTRACTED]
- [[box_solid()]] - `calls` [INFERRED]
- [[bracket_solid()]] - `calls` [INFERRED]
- [[cone_apex_solid()]] - `calls` [INFERRED]
- [[cone_bare_apex_solid()]] - `calls` [INFERRED]
- [[cross_hole_solid()]] - `calls` [INFERRED]
- [[cut_cone_solid()]] - `calls` [INFERRED]
- [[cut_cylinder_solid()]] - `calls` [INFERRED]
- [[cylinder_solid()]] - `calls` [INFERRED]
- [[frustum_solid()]] - `calls` [INFERRED]
- [[rounded_cylinder_solid()]] - `calls` [INFERRED]
- [[sphere_cap_solid()]] - `calls` [INFERRED]
- [[torus_piece_solid()]] - `calls` [INFERRED]
- [[wedge_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_23