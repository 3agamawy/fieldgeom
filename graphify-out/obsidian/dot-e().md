---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L335"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_23
---

# .e()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:335](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:335)

```python
    def e(self, curve, v0, v1, same=True):
        self.edges.append([curve, v0, v1, same])
        return len(self.edges) - 1
```
<!-- context:end -->

## Connections
- [[dot-seg()]] - `calls` [EXTRACTED]
- [[Solid_3]] - `method` [EXTRACTED]
- [[box_solid()]] - `calls` [INFERRED]
- [[bracket_solid()]] - `calls` [INFERRED]
- [[check_text()]] - `indirect_call` [INFERRED]
- [[cone_apex_solid()]] - `calls` [INFERRED]
- [[cone_bare_apex_solid()]] - `calls` [INFERRED]
- [[cross_hole_solid()]] - `calls` [INFERRED]
- [[cut_cone_solid()]] - `calls` [INFERRED]
- [[cut_cylinder_solid()]] - `calls` [INFERRED]
- [[cylinder_solid()]] - `calls` [INFERRED]
- [[frustum_solid()]] - `calls` [INFERRED]
- [[main()_11]] - `indirect_call` [INFERRED]
- [[main()_12]] - `indirect_call` [INFERRED]
- [[rounded_cylinder_solid()]] - `calls` [INFERRED]
- [[sphere_bands_solid()]] - `calls` [INFERRED]
- [[sphere_cap_solid()]] - `calls` [INFERRED]
- [[sphere_solid()]] - `calls` [INFERRED]
- [[strict_json()]] - `indirect_call` [INFERRED]
- [[torus_piece_solid()]] - `calls` [INFERRED]
- [[torus_solid()]] - `calls` [INFERRED]
- [[wedge_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_23