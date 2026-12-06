---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L229"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
---

# .v()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:229](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:229)

```python
    def v(self, p):
        self.verts.append(tuple(float(c) for c in p))
        return len(self.verts) - 1
```
<!-- context:end -->

## Connections
- [[Solid_2]] - `method` [EXTRACTED]
- [[box_solid()]] - `calls` [INFERRED]
- [[bracket_solid()]] - `calls` [INFERRED]
- [[cone_apex_solid()]] - `calls` [INFERRED]
- [[cone_bare_apex_solid()]] - `calls` [INFERRED]
- [[cut_cylinder_solid()]] - `calls` [INFERRED]
- [[cylinder_solid()]] - `calls` [INFERRED]
- [[frustum_solid()]] - `calls` [INFERRED]
- [[rounded_cylinder_solid()]] - `calls` [INFERRED]
- [[sphere_cap_solid()]] - `calls` [INFERRED]
- [[sphere_solid()]] - `calls` [INFERRED]
- [[torus_solid()]] - `calls` [INFERRED]
- [[wedge_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Solid_Builders