---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L815"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_23
---

# cross_hole_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:815](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:815)

```python
def cross_hole_solid(name, big, h, small, n=32):
    """A cylinder about z, from -h to h, with a hole drilled through it along x. The two closed
    curves where the hole meets the cylinder are no conics. The file gives each as a cubic
    B-spline curve fitted to it, as CAD systems do: it lies within a few hundredths of a micron
    of both faces, and not on them."""
    o, bottom, top = (0.0, 0.0, 0.0), (0.0, 0.0, -h), (0.0, 0.0, h)
    s = Solid(name, ('d', ('cyl', o, Z, big, -h, h), ('cyl', o, X, small, -1000.0, 1000.0)))
    s.gap = 1e-4
    # The seam of the big cylinder is on the side the hole does not reach.
    vb, vt = s.v((0.0, big, -h)), s.v((0.0, big, h))
    eb = s.e(s.circle(bottom, Z, Y, big), vb, vb)
    et = s.e(s.circle(top, Z, Y, big), vt, vt)
    es = s.seg(vb, vt)
    rims = []
    for side in (1.0, -1.0):
        def point(a, side=side):
            c, sn = math.cos(2 * PI * a), math.sin(2 * PI * a)
            return (side * math.sqrt(big * big - small * small * c * c), small * c, small * sn)

        def slope(a, side=side):
            c, sn = math.cos(2 * PI * a), math.sin(2 * PI * a)
            x = side * small * small * c * sn / math.sqrt(big * big - small * small * c * c)
            return mul((x, -small * sn, small * c), 2 * PI)
        # The edge starts at the top of the hole, a quarter of the way along its curve, and so
        # passes the place where the curve starts.
        v = s.v(point(0.25))
        e = s.e(s.spline(*fitted_closed_spline(point, slope, n)), v, v)
        s.ranges[e] = (0.25 * n, 1.25 * n)
        rims.append((v, e))
    (vp, ep), (vm, em) = rims
    seam = s.seg(vm, vp)
    s.f(s.plane(bottom, Z, X), False, [[(eb, False)]])
    s.f(s.cyl(o, Z, Y, big), True,
        [[(eb, True), (es, True), (et, False), (es, False)], [(ep, False)], [(em, True)]])
    # The wall of the hole: material is outside it, so the face looks at the hole's axis.
    s.f(s.cyl(o, X, Z, small), False, [[(seam, True), (ep, True), (seam, False), (em, False)]])
    s.f(s.plane(top, Z, X), True, [[(et, True)]])
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()_1]] - `calls` [INFERRED]
- [[dot-cyl()]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-plane()]] - `calls` [INFERRED]
- [[dot-point()_2]] - `indirect_call` [INFERRED]
- [[dot-seg()]] - `calls` [INFERRED]
- [[dot-spline()_1]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[A cylinder about z, from -h to h, with a hole drilled through it along x. The…]] - `rationale_for` [EXTRACTED]
- [[Solid_3]] - `calls` [EXTRACTED]
- [[fitted_closed_spline()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[point()_1]] - `contains` [EXTRACTED]
- [[slope()]] - `indirect_call` [INFERRED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_23