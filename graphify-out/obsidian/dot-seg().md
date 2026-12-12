---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L339"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_23
---

# .seg()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:339](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:339)

```python
    def seg(self, v0, v1):
        """A straight edge from v0 to v1."""
        return self.e(self.line(self.verts[v0], unit(sub(self.verts[v1], self.verts[v0]))), v0, v1)
```
<!-- context:end -->

## Connections
- [[dot-e()]] - `calls` [EXTRACTED]
- [[dot-line()_2]] - `calls` [EXTRACTED]
- [[A straight edge from v0 to v1.]] - `rationale_for` [EXTRACTED]
- [[Solid_3]] - `method` [EXTRACTED]
- [[bracket_solid()]] - `calls` [INFERRED]
- [[cone_apex_solid()]] - `calls` [INFERRED]
- [[cross_hole_solid()]] - `calls` [INFERRED]
- [[cut_cone_solid()]] - `calls` [INFERRED]
- [[cut_cylinder_solid()]] - `calls` [INFERRED]
- [[cylinder_solid()]] - `calls` [INFERRED]
- [[frustum_solid()]] - `calls` [INFERRED]
- [[rounded_cylinder_solid()]] - `calls` [INFERRED]
- [[sub()_1]] - `calls` [EXTRACTED]
- [[torus_piece_solid()]] - `calls` [INFERRED]
- [[unit()_13]] - `calls` [EXTRACTED]
- [[wedge_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_23