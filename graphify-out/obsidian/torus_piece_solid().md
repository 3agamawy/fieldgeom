---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L625"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# torus_piece_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:625](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:625)

```python
def torus_piece_solid(name, c, big, small, a0, a1):
    """A small piece of a ring, as a rounded edge has it: the quarter of the tube that faces the
    axis and down, between two planes through the axis at the angles a0 < a1. Its torus face is
    bounded in both of the torus's angles, and by no whole circle."""
    u = lambda a: (math.cos(a), math.sin(a), 0.0)   # away from the axis
    t = lambda a: (-math.sin(a), math.cos(a), 0.0)  # the way the angle grows
    s = Solid(name, ('i', ('torus', c, Z, big, small), ('half', c, Z),
                     ('cyl', c, Z, big, -10.0 * small, 10.0 * small),
                     ('half', c, neg(t(a0))), ('half', c, t(a1))))
    low = sub(c, mul(Z, small))
    vc = [s.v(add(c, mul(u(a), big))) for a in (a0, a1)]           # on the tube's centre line
    vi = [s.v(add(c, mul(u(a), big - small))) for a in (a0, a1)]   # nearest to the axis
    vb = [s.v(add(low, mul(u(a), big))) for a in (a0, a1)]         # lowest
    ec = s.e(s.circle(c, Z, X, big), vc[0], vc[1])
    ei = s.e(s.circle(c, Z, X, big - small), vi[0], vi[1])
    eb = s.e(s.circle(low, Z, X, big), vb[0], vb[1])
    li = [s.seg(vc[k], vi[k]) for k in (0, 1)]
    lb = [s.seg(vc[k], vb[k]) for k in (0, 1)]
    # A quarter of the tube's circle, from the point nearest to the axis down to the lowest.
    ta = [s.e(s.circle(s.verts[vc[k]], neg(t(a)), u(a), small), vi[k], vb[k])
          for k, a in ((0, a0), (1, a1))]
    s.f(s.torus(c, Z, X, big, small), True,
        [[(ei, True), (ta[1], True), (eb, False), (ta[0], False)]])
    s.f(s.plane(c, Z, X), True, [[(ec, True), (li[1], True), (ei, False), (li[0], False)]])
    s.f(s.cyl(c, Z, X, big), True, [[(eb, True), (lb[1], False), (ec, False), (lb[0], True)]])
    s.f(s.plane(s.verts[vc[0]], neg(t(a0)), u(a0)), True,
        [[(li[0], True), (ta[0], True), (lb[0], False)]])
    s.f(s.plane(s.verts[vc[1]], t(a1), u(a1)), True,
        [[(lb[1], True), (ta[1], False), (li[1], False)]])
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()_1]] - `calls` [INFERRED]
- [[dot-cyl()]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-plane()_1]] - `calls` [INFERRED]
- [[dot-seg()]] - `calls` [INFERRED]
- [[dot-torus()_1]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[A small piece of a ring, as a rounded edge has it the quarter of the tube that…]] - `rationale_for` [EXTRACTED]
- [[Solid_3]] - `calls` [EXTRACTED]
- [[add()_3]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[sub()_1]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23