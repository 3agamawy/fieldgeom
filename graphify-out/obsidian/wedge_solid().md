---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L644"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
---

# wedge_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:644](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:644)

```python
def wedge_solid(name):
    """What a cylinder lying on a slab leaves beside the line where the two touch. Along that
    line the slab's face and the cylinder's face fold onto each other: their outward normals are
    opposite there, so the edge has no side of its own. Sizes 6, 8, 10, so every vertex is exact."""
    r, w, x1 = 10.0, 20.0, 8.0
    z1 = r - math.sqrt(r * r - x1 * x1)  # 4
    axis_o = (0.0, 0.0, r)
    s = Solid(name, ('d', ('box', (0.0, 0.0, 0.0), (x1, w, r)),
                     ('cyl', axis_o, Y, r, -1000.0, 1000.0)))
    a = [s.v((0.0, y, 0.0)) for y in (0.0, w)]
    b = [s.v((x1, y, 0.0)) for y in (0.0, w)]
    c = [s.v((x1, y, z1)) for y in (0.0, w)]
    ab = [s.seg(a[k], b[k]) for k in (0, 1)]
    bc = [s.seg(b[k], c[k]) for k in (0, 1)]
    ac = [s.e(s.circle((0.0, y, r), neg(Y), X, r), a[k], c[k]) for k, y in ((0, 0.0), (1, w))]
    aa, bb, cc = s.seg(a[0], a[1]), s.seg(b[0], b[1]), s.seg(c[0], c[1])
    s.f(s.plane((0.0, 0.0, 0.0), neg(Z), X), True,
        [[(aa, True), (ab[1], True), (bb, False), (ab[0], False)]])
    s.f(s.plane((x1, 0.0, 0.0), X, Y), True,
        [[(bb, True), (bc[1], True), (cc, False), (bc[0], False)]])
    s.f(s.cyl(axis_o, Y, X, r), False, [[(ac[0], True), (cc, True), (ac[1], False), (aa, False)]])
    s.f(s.plane((0.0, 0.0, 0.0), neg(Y), X), True, [[(ab[0], True), (bc[0], True), (ac[0], False)]])
    s.f(s.plane((0.0, w, 0.0), Y, X), True, [[(ac[1], True), (bc[1], False), (ab[1], False)]])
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
- [[Solid_2]] - `calls` [EXTRACTED]
- [[What a cylinder lying on a slab leaves beside the line where the two touch.…]] - `rationale_for` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Fixture_Solid_Builders