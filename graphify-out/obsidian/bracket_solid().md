---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L539"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# bracket_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:539](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:539)

```python
def bracket_solid(name):
    """A bent plate: two legs joined by a bend, one hole through each leg. Genus 2."""
    t, rf, w, l1, l2 = 4.0, 3.0, 24.0, 40.0, 32.0
    c = t + rf
    big = 1000.0
    hx, hy, rh1 = 26.0, 12.0, 4.0   # hole through the horizontal leg, along z
    hz, hy2, rh2 = 21.0, 12.0, 3.5  # hole through the vertical leg, along x
    axis_o = (c, 0.0, c)
    profile = ('i', ('u', ('box', (0.0, 0.0, 0.0), (l1, w, t)), ('box', (0.0, 0.0, 0.0), (t, w, l2)),
                     ('d', ('box', (0.0, 0.0, 0.0), (c, w, c)), ('cyl', axis_o, Y, rf, -big, big))),
               ('u', ('half', (c, 0.0, 0.0), neg(X)), ('half', (0.0, 0.0, c), neg(Z)),
                ('cyl', axis_o, Y, c, -big, big)))
    twin = ('d', ('d', profile, ('cyl', (hx, hy, 0.0), Z, rh1, -big, big)),
            ('cyl', (0.0, hy2, hz), X, rh2, -big, big))
    s = Solid(name, twin)
    pts = [(c, 0.0), (l1, 0.0), (l1, t), (c, t), (t, c), (t, l2), (0.0, l2), (0.0, c)]
    arcs = {3: (rf, False), 7: (c, True)}  # profile edge -> (radius, runs with its circle)
    va = [s.v((x, 0.0, z)) for (x, z) in pts]
    vb = [s.v((x, w, z)) for (x, z) in pts]
    ea, eb = [], []
    for k in range(8):
        n = (k + 1) % 8
        for (vs, ys, out) in ((va, 0.0, ea), (vb, w, eb)):
            if k in arcs:
                r, same = arcs[k]
                out.append(s.e(s.circle((c, ys, c), neg(Y), X, r), vs[k], vs[n], same))
            else:
                out.append(s.seg(vs[k], vs[n]))
    ey = [s.seg(va[k], vb[k]) for k in range(8)]
    lateral = []
    for k in range(8):
        n = (k + 1) % 8
        loop = [(ey[k], True), (eb[k], True), (ey[n], False), (ea[k], False)]
        if k in arcs:
            r, convex = arcs[k]
            lateral.append(s.f(s.cyl(axis_o, Y, X, r), convex, [loop]))
        else:
            d = unit(sub(s.verts[va[n]], s.verts[va[k]]))
            lateral.append(s.f(s.plane(s.verts[va[k]], cross(Y, d), Y), True, [loop]))
    s.f(s.plane((0.0, 0.0, 0.0), neg(Y), X), True, [[(ea[k], True) for k in range(8)]])
    s.f(s.plane((0.0, w, 0.0), Y, X), True, [[(eb[k], False) for k in reversed(range(8))]])
    # Hole 1: one cylindrical face with a seam.
    h1b, h1t = s.v((hx + rh1, hy, 0.0)), s.v((hx + rh1, hy, t))
    c1b = s.e(s.circle((hx, hy, 0.0), Z, X, rh1), h1b, h1b)
    c1t = s.e(s.circle((hx, hy, t), Z, X, rh1), h1t, h1t)
    seam = s.seg(h1b, h1t)
    s.f(s.cyl((hx, hy, 0.0), Z, X, rh1), False,
        [[(seam, True), (c1t, True), (seam, False), (c1b, False)]])
    s.faces[lateral[0]][2].append([(c1b, True)])   # bottom of the horizontal leg, normal -z
    s.faces[lateral[2]][2].append([(c1t, False)])  # its top, normal +z
    s.bound_reversed.add((lateral[0], 1))
    # Hole 2: two half cylinders.
    a0, a1 = s.v((0.0, hy2 + rh2, hz)), s.v((0.0, hy2 - rh2, hz))
    b0, b1 = s.v((t, hy2 + rh2, hz)), s.v((t, hy2 - rh2, hz))
    ca = s.circle((0.0, hy2, hz), X, Y, rh2)
    cb = s.circle((t, hy2, hz), X, Y, rh2)
    a_up, a_dn = s.e(ca, a0, a1), s.e(ca, a1, a0)
    b_up, b_dn = s.e(cb, b0, b1), s.e(cb, b1, b0)
    q0, q1 = s.seg(a0, b0), s.seg(a1, b1)
    hole2 = s.cyl((0.0, hy2, hz), X, Y, rh2)
    s.f(hole2, False, [[(q0, True), (b_up, True), (q1, False), (a_up, False)]])
    s.f(hole2, False, [[(q1, True), (b_dn, True), (q0, False), (a_dn, False)]])
    s.faces[lateral[6]][2].append([(a_up, True), (a_dn, True)])    # outer side, normal -x
    s.faces[lateral[4]][2].append([(b_dn, False), (b_up, False)])  # inner side, normal +x
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [INFERRED]
- [[dot-cyl()]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-plane()]] - `calls` [INFERRED]
- [[dot-seg()]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[A bent plate two legs joined by a bend, one hole through each leg. Genus 2.]] - `rationale_for` [EXTRACTED]
- [[Solid_2]] - `calls` [EXTRACTED]
- [[cross()_1]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders