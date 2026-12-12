---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L1006"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_23
---

# cut_cone_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1006](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1006)

```python
def cut_cone_solid(name, r0, height, d, zc):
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
    par = s.e(s.parabola(vertex, n, neg(up), focal), q1, q2)
    s.f(s.plane(o, neg(Z), X), True,
        [[(arc_b, False), (chord_q, False), (arc_a, False), (chord_f, False)]])
    s.f(s.cone(o, neg(Z), X, r0, math.atan(tan_a)), True,
        [[(arc_a, True), (par, True), (arc_b, True), (hyp, True)]])
    s.f(s.plane((d, 0.0, 0.0), X, Y), True, [[(chord_f, True), (hyp, False)]])
    s.f(s.plane((0.0, 0.0, zc), n, Y), True, [[(chord_q, True), (par, False)]])
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()_1]] - `calls` [INFERRED]
- [[dot-cone()_1]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-hyperbola()]] - `calls` [INFERRED]
- [[dot-parabola()]] - `calls` [INFERRED]
- [[dot-plane()_1]] - `calls` [INFERRED]
- [[dot-seg()]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[A cone, base radius r0 at z = 0 and apex at `height`, cut by two planes. The…]] - `rationale_for` [EXTRACTED]
- [[Solid_3]] - `calls` [EXTRACTED]
- [[dot()_7]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[sub()_1]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_23