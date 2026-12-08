---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L788"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# circle_as_spline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:788](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:788)

```python
def circle_as_spline(c, r, elevate=0):
    """The circle of radius r about c, level, as a closed B-spline curve with weights that starts
    at +x: four quarter arcs of degree 2, each written `elevate` degrees higher than it needs.
    Knots 0 to 4. Every form is the circle exactly."""
    half = math.sqrt(0.5)
    corners = [(1, 0), (1, 1), (0, 1), (-1, 1), (-1, 0), (-1, -1), (0, -1), (1, -1), (1, 0)]
    pts = [add(c, (r * x, r * y, 0.0)) for (x, y) in corners]
    wts = [1.0, half] * 4 + [1.0]
    out_pts, out_wts = [pts[0]], [1.0]
    for q in range(4):
        # One arc as points times weights, and weights: raising the degree is linear in those.
        hp = [(mul(pts[2 * q + j], wts[2 * q + j]), wts[2 * q + j]) for j in range(3)]
        for _ in range(elevate):
            m = float(len(hp))
            hp = ([hp[0]] +
                  [(add(mul(hp[i - 1][0], i / m), mul(hp[i][0], 1.0 - i / m)),
                    hp[i - 1][1] * (i / m) + hp[i][1] * (1.0 - i / m)) for i in range(1, len(hp))] +
                  [hp[-1]])
        for (xyz, wt) in hp[1:]:
            out_pts.append(div(xyz, wt))
            out_wts.append(wt)
    degree = 2 + elevate
    knots = ([0.0] * (degree + 1) + [float(q) for q in (1, 2, 3) for _ in range(degree)] +
             [4.0] * (degree + 1))
    return degree, out_pts, out_wts, knots
```
<!-- context:end -->

## Connections
- [[The circle of radius r about c, level, as a closed B-spline curve with weights…]] - `rationale_for` [EXTRACTED]
- [[add()_2]] - `calls` [EXTRACTED]
- [[div()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[sphere_bands_solid()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers