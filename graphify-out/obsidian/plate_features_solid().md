---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 307"
location: "L724"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_307
---

# plate_features_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:724](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:724)

```python
def plate_features_solid(name, size, features):
    """A plate from (0, 0, 0) to `size` with round features on its top, each about an axis along z.
    What each feature is, is known here, which is what the recogniser of round features is tested
    against (docs/specs/PHASE_1_5.md, #23). A feature is a tuple:
      ('hole', x, y, r)                 a hole through the plate, its wall one face with a seam
      ('hole2', x, y, r)                the same with its wall in two halves
      ('blind', x, y, r, depth)         a hole with a flat floor
      ('csk', x, y, r, r_top)           a through hole with a countersink of 90 degrees
      ('cbore', x, y, r, r_big, depth)  a through hole with a counterbore
      ('drill', x, y, r, depth, tip)    a hole that ends in a cone with its apex `tip` deeper
      ('boss', x, y, r, h)              a round boss standing on the top
      ('pin2', x, y, r, h)              the same with its wall in two halves
    Its genus is the number of features that go through."""
    lo, (length, width, t) = (0.0, 0.0, 0.0), size
    s = box_solid(name, lo, size)
    bottom, top = 4, 5  # box_solid makes its faces in this order: -x, +x, -y, +y, -z, +z
    cuts, adds = [], []

    def ring(c, r):
        v = s.v(add(c, mul(X, r)))
        return s.e(s.circle(c, Z, X, r), v, v), v

    def wall(surf, material, below, above):
        """One face between two rings, with a seam."""
        (e0, v0), (e1, v1) = below, above
        seam = s.seg(v0, v1)
        if material:
            s.f(surf, True, [[(e0, True), (seam, True), (e1, False), (seam, False)]])
        else:
            s.f(surf, False, [[(seam, True), (e1, True), (seam, False), (e0, False)]])

    def halves(c0, c1, r):
        """The two rings of a wall in two halves: each ring is two edges."""
        a0, a1 = s.v(add(c0, mul(X, r))), s.v(sub(c0, mul(X, r)))
        b0, b1 = s.v(add(c1, mul(X, r))), s.v(sub(c1, mul(X, r)))
        ca, cb = s.circle(c0, Z, X, r), s.circle(c1, Z, X, r)
        a_up, a_dn = s.e(ca, a0, a1), s.e(ca, a1, a0)
        b_up, b_dn = s.e(cb, b0, b1), s.e(cb, b1, b0)
        return a_up, a_dn, b_up, b_dn, s.seg(a0, b0), s.seg(a1, b1)

    for f in features:
        kind, x, y, r = f[0], f[1], f[2], f[3]
        at = lambda z: (x, y, z)
        if kind == 'hole':
            below, above = ring(at(0.0), r), ring(at(t), r)
            wall(s.cyl(at(0.0), Z, X, r), False, below, above)
            s.faces[bottom][2].append([(below[0], True)])
            s.faces[top][2].append([(above[0], False)])
            cuts.append(('cyl', at(0.0), Z, r, -1.0, t + 1.0))
        elif kind == 'hole2':
            a_up, a_dn, b_up, b_dn, q0, q1 = halves(at(0.0), at(t), r)
            surf = s.cyl(at(0.0), Z, X, r)
            s.f(surf, False, [[(q0, True), (b_up, True), (q1, False), (a_up, False)]])
            s.f(surf, False, [[(q1, True), (b_dn, True), (q0, False), (a_dn, False)]])
            s.faces[bottom][2].append([(a_up, True), (a_dn, True)])
            s.faces[top][2].append([(b_dn, False), (b_up, False)])
            cuts.append(('cyl', at(0.0), Z, r, -1.0, t + 1.0))
        elif kind == 'blind':
            depth = f[4]
            below, above = ring(at(t - depth), r), ring(at(t), r)
            wall(s.cyl(at(t - depth), Z, X, r), False, below, above)
            s.f(s.plane(at(t - depth), Z, X), True, [[(below[0], True)]])
            s.faces[top][2].append([(above[0], False)])
            cuts.append(('cyl', at(t - depth), Z, r, 0.0, depth + 1.0))
        elif kind == 'csk':
            r_top = f[4]
            deep = r_top - r  # 90 degrees between the walls of the cone: it widens by its height
            below, neck, above = ring(at(0.0), r), ring(at(t - deep), r), ring(at(t), r_top)
            wall(s.cyl(at(0.0), Z, X, r), False, below, neck)
            wall(s.cone(at(t - deep), Z, X, r, math.atan(1.0)), False, neck, above)
            s.faces[bottom][2].append([(below[0], True)])
            s.faces[top][2].append([(above[0], False)])
            cuts.append(('cyl', at(0.0), Z, r, -1.0, t + 1.0))
            cuts.append(('cone', at(t - deep), Z, r, 1.0, 0.0, deep + 1.0))
        elif kind == 'cbore':
            r_big, depth = f[4], f[5]
            below, neck = ring(at(0.0), r), ring(at(t - depth), r)
            step, above = ring(at(t - depth), r_big), ring(at(t), r_big)
            wall(s.cyl(at(0.0), Z, X, r), False, below, neck)
            s.f(s.plane(at(t - depth), Z, X), True, [[(step[0], True)], [(neck[0], False)]])
```
*… 38 more lines: [tools/gen_step_fixtures.py:724-841](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:724)*
<!-- context:end -->

## Connections
- [[A plate from (0, 0, 0) to `size` with round features on its top, each about an…]] - `rationale_for` [EXTRACTED]
- [[box_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[halves()]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[ring()_2]] - `contains` [EXTRACTED]
- [[wall()]] - `contains` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_307