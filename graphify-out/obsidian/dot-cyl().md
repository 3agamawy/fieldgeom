---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L323"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_23
---

# .cyl()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:323](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:323)

```python
    def cyl(self, o, axis, ref, r):
        return self._s(Geo('cylinder', o, axis, ref, (r,)))
```
<!-- context:end -->

## Connections
- [[dot-_s()]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[Solid_2]] - `method` [EXTRACTED]
- [[bracket_solid()]] - `calls` [INFERRED]
- [[cross_hole_solid()]] - `calls` [INFERRED]
- [[cut_cylinder_solid()]] - `calls` [INFERRED]
- [[cylinder_solid()]] - `calls` [INFERRED]
- [[rounded_cylinder_solid()]] - `calls` [INFERRED]
- [[torus_piece_solid()]] - `calls` [INFERRED]
- [[wedge_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_23