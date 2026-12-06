---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Diagnostics Test Helpers"
location: "L775"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# A closed cubic B-spline curve through n points of a closed curve, with the…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:775-785](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:775)

```python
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
- [[fitted_closed_spline()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostics_Test_Helpers