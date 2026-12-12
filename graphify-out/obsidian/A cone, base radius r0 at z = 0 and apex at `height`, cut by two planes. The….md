---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Community 23"
location: "L1007"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_23
---

# A cone, base radius r0 at z = 0 and apex at `height`, cut by two planes. The…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1007-1031](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1007)

```python
    """A cone, base radius r0 at z = 0 and apex at `height`, cut by two planes. The plane x = d
    is parallel to the axis and meets the cone in a hyperbola. The other plane is parallel to the
    cone's line on its -x side, passes the axis at height zc, meets the cone in a parabola and
    takes the apex away. The two cuts do not meet."""
    o = (0.0, 0.0, 0.0)
    tan_a = r0 / height
    slant = math.hypot(r0, height)
    up = (r0 / slant, 0.0, height / slant)   # along the cone's line on its -x side, upwards
    n = (-height / slant, 0.0, r0 / slant)   # the normal of the second plane, out of the solid
    s = Solid(name, ('i', ('cone', o, neg(Z), r0, tan_a, -height, 0.0), ('half', (d, 0.0, 0.0), X),
                     ('half', (0.0, 0.0, zc), n)))
    yf = math.sqrt(r0 * r0 - d * d)
    xq = -zc * r0 / height                   # where the second plane meets the base
    yq = math.sqrt(r0 * r0 - xq * xq)
    f1, f2 = s.v((d, yf, 0.0)), s.v((d, -yf, 0.0))
    q1, q2 = s.v((xq, yq, 0.0)), s.v((xq, -yq, 0.0))
    base = s.circle(o, Z, X, r0)
    arc_a, arc_b = s.e(base, f1, q1), s.e(base, q2, f2)
    chord_f, chord_q = s.seg(f2, f1), s.seg(q1, q2)
    # The hyperbola has its centre at the apex's height and opens downwards.
    hyp = s.e(s.hyperbola((d, 0.0, height), X, neg(Z), d / tan_a, d), f2, f1)
    # The parabola has its vertex on the cone's line on the +x side and opens down that plane.
    zv = 0.5 * (zc + height)
    vertex = ((height - zv) * tan_a, 0.0, zv)
    focal = yq * yq / (4.0 * dot(sub(s.verts[q1], vertex), neg(up)))
```
<!-- context:end -->

## Connections
- [[cut_cone_solid()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_23