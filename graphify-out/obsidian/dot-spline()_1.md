---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L310"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# .spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:310](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:310)

```python
    def spline(self, degree, points, weights, knots):
        return self._c(spline_geo(degree, points, weights, knots))
```
<!-- context:end -->

## Connections
- [[dot-_c()]] - `calls` [EXTRACTED]
- [[Solid_3]] - `method` [EXTRACTED]
- [[cross_hole_solid()]] - `calls` [INFERRED]
- [[sphere_bands_solid()]] - `calls` [INFERRED]
- [[spline_geo()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23