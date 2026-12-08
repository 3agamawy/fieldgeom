---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L774"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# fitted_closed_spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:774](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:774)

```python
def fitted_closed_spline(point, slope, n):
    """A closed cubic B-spline curve through n points of a closed curve, with the curve's own
    slopes there. `point(a)` and `slope(a)` give the curve and its derivative for a from 0 to 1.
    Between the n points the result is close to the curve and not on it. Knots 0, 1, ... n."""
    pts = []
    for i in range(n):
        a0, a1 = i / float(n), ((i + 1) % n) / float(n)
        p0, p1 = point(a0), point(a1)
        pts += [p0, add(p0, div(slope(a0), 3.0 * n)), sub(p1, div(slope(a1), 3.0 * n))]
    pts.append(pts[0])
    knots = [0.0] * 4 + [float(i) for i in range(1, n) for _ in range(3)] + [float(n)] * 4
    return 3, pts, None, knots
```
<!-- context:end -->

## Connections
- [[A closed cubic B-spline curve through n points of a closed curve, with the…]] - `rationale_for` [EXTRACTED]
- [[add()_2]] - `calls` [EXTRACTED]
- [[cross_hole_solid()]] - `calls` [EXTRACTED]
- [[div()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers