---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Community 23"
location: "L816"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_23
---

# A cylinder about z, from -h to h, with a hole drilled through it along x. The…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:816-832](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:816)

```python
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
```
<!-- context:end -->

## Connections
- [[cross_hole_solid()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_23