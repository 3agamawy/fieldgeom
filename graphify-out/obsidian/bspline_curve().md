---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1304"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Expected_Geometry_Data
---

# bspline_curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1304](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1304)

```python
    def bspline_curve(w, k, a=s.verts[edge0[1]], b=s.verts[edge0[2]]):
        return w.add("B_SPLINE_CURVE_WITH_KNOTS('',1,(#%d,#%d),.POLYLINE_FORM.,.F.,.F.,(2,2),"
                     "(0.,1.),.UNSPECIFIED.)" % (w.point(a, k), w.point(b, k))), 'b_spline'
```
<!-- context:end -->

## Connections
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/INFERRED #community/Expected_Geometry_Data