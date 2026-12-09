---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Diagnostics Test Helpers"
location: "L892"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# A ball in three faces of one sphere: below a level circle, between two, and…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:892-916](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:892)

```python
    """A ball in three faces of one sphere: below a level circle, between two, and above the
    second. The upper circle is written as a B-spline curve. With `split` it is two edges that
    meet in two vertices just before the place where the curve starts and ends: one edge is the
    short stretch between them, and the other runs on past that place around the rest."""
    s = Solid(name, ('sphere', c, r))
    c0, c1 = add(c, mul(Z, z0)), add(c, mul(Z, z1))
    r0, r1 = math.sqrt(r * r - z0 * z0), math.sqrt(r * r - z1 * z1)
    v0 = s.v(add(c0, mul(X, r0)))
    e0 = s.e(s.circle(c0, Z, X, r0), v0, v0)
    data = circle_as_spline(c1, r1, elevate)
    upper = s.spline(*data)
    if split:
        ta, tb = 4.0 - 3e-4, 4.0 - 1e-4
        va, vb = s.v(spline_point(data, ta)), s.v(spline_point(data, tb))
        short, rest = s.e(upper, va, vb), s.e(upper, vb, va)
        s.ranges[short] = (ta, tb)
        s.ranges[rest] = (tb, ta + 4.0)
        along, back = [(short, True), (rest, True)], [(rest, False), (short, False)]
    else:
        v1 = s.v(add(c1, mul(X, r1)))
        e1 = s.e(upper, v1, v1)
        s.ranges[e1] = (0.0, 4.0)
        along, back = [(e1, True)], [(e1, False)]
    ball = s.sphere(c, Z, X, r)
    s.f(ball, True, [[(e0, False)]])
```
<!-- context:end -->

## Connections
- [[sphere_bands_solid()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostics_Test_Helpers