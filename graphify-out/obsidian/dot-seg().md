---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L268"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
---

# .seg()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:268](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:268)

```python
    def seg(self, v0, v1):
        """A straight edge from v0 to v1."""
        return self.e(self.line(self.verts[v0], unit(sub(self.verts[v1], self.verts[v0]))), v0, v1)
```
<!-- context:end -->

## Connections
- [[dot-e()]] - `calls` [EXTRACTED]
- [[dot-line()]] - `calls` [EXTRACTED]
- [[A straight edge from v0 to v1.]] - `rationale_for` [EXTRACTED]
- [[Solid_2]] - `method` [EXTRACTED]
- [[bracket_solid()]] - `calls` [INFERRED]
- [[cone_apex_solid()]] - `calls` [INFERRED]
- [[cut_cylinder_solid()]] - `calls` [INFERRED]
- [[cylinder_solid()]] - `calls` [INFERRED]
- [[frustum_solid()]] - `calls` [INFERRED]
- [[rounded_cylinder_solid()]] - `calls` [INFERRED]
- [[sub()]] - `calls` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]
- [[wedge_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Solid_Builders