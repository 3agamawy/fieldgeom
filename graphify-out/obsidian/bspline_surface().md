---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L1582"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# bspline_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1582](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1582)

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
- [[add()_2]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers