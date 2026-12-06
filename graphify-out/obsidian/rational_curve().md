---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L1292"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# rational_curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1292](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1292)

```python
    def rational_curve(w, k, a=s.verts[edge3[1]], b=s.verts[edge3[2]]):
        # A quarter circle from a to b that leaves the box sideways: control points a, m, b with
        # the weights 1, cos(45 degrees), 1. The reader draws it and does not evaluate it.
        half = 0.5 * (b[0] - a[0])
        m = (a[0] + half, a[1] + half, a[2])
        return w.add("(BOUNDED_CURVE()B_SPLINE_CURVE(2,(#%d,#%d,#%d),.CIRCULAR_ARC.,.F.,.F.)"
                     "B_SPLINE_CURVE_WITH_KNOTS((3,3),(0.,1.),.UNSPECIFIED.)CURVE()"
                     "GEOMETRIC_REPRESENTATION_ITEM()RATIONAL_B_SPLINE_CURVE((1.,%s,1.))"
                     "REPRESENTATION_ITEM(''))" %
                     (w.point(a, k), w.point(m, k), w.point(b, k), real(math.sqrt(0.5)))), 'b_spline'
```
<!-- context:end -->

## Connections
- [[real()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers