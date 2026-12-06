---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1338"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Expected_Geometry_Data
---

# end_patch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1338](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1338)

```python
    def end_patch(w, k):
        pts = [[w.point((40.0, y, z), k) for z in (-1.0, 5.0)] for y in (-1.0, 25.0)]
        return w.add("B_SPLINE_SURFACE_WITH_KNOTS('',1,1,((#%d,#%d),(#%d,#%d)),.PLANE_SURF.,.F.,"
                     ".F.,.F.,(2,2),(2,2),(0.,1.),(0.,1.),.UNSPECIFIED.)" %
                     (pts[0][0], pts[0][1], pts[1][0], pts[1][1])), 'b_spline'
```
<!-- context:end -->

## Connections
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/INFERRED #community/Expected_Geometry_Data