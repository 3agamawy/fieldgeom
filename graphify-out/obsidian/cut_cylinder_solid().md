---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L503"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
---

# cut_cylinder_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:503](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:503)

```python
def cut_cylinder_solid(name, c0, r, h, phi):
    pc = add(c0, mul(Z, h))
    n = (math.sin(phi), 0.0, math.cos(phi))
    major = (math.cos(phi), 0.0, -math.sin(phi))
    s = Solid(name, ('i', ('cyl', c0, Z, r, 0.0, 10.0 * h), ('half', pc, n)))
    vb = s.v(add(c0, mul(X, r)))
    vt = s.v(add(c0, (r, 0.0, h - r * math.tan(phi))))
    eb = s.e(s.circle(c0, Z, X, r), vb, vb)
    ee = s.e(s.ellipse(pc, n, major, r / math.cos(phi), r), vt, vt)
    es = s.seg(vb, vt)
    s.f(s.plane(c0, neg(Z), X), True, [[(eb, False)]])
    s.f(s.cyl(c0, Z, X, r), True, [[(eb, True), (es, True), (ee, False), (es, False)]])
    # The file gives this plane a reference direction that is not perpendicular to its normal.
    s.f(s.plane(pc, n, X), True, [[(ee, True)]])
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [INFERRED]
- [[dot-cyl()]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-ellipse()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-plane()]] - `calls` [INFERRED]
- [[dot-seg()]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[Solid_2]] - `calls` [EXTRACTED]
- [[add()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Fixture_Solid_Builders