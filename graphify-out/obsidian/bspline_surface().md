---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L1293"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# bspline_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1293](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1293)

```python
    def bspline_surface(w, k, g=top):
        o, x, y, _ = g.frame
        pts = [[w.point(add(o, add(mul(x, a), mul(y, b))), k) for b in (-50.0, 50.0)]
               for a in (-50.0, 50.0)]
        return w.add("B_SPLINE_SURFACE_WITH_KNOTS('',1,1,((#%d,#%d),(#%d,#%d)),.PLANE_SURF.,.F.,"
                     ".F.,.F.,(2,2),(2,2),(0.,1.),(0.,1.),.UNSPECIFIED.)" %
                     (pts[0][0], pts[0][1], pts[1][0], pts[1][1])), 'b_spline'
```
<!-- context:end -->

## Connections
- [[add()]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry