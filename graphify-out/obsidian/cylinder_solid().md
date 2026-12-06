---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L435"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
---

# cylinder_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:435](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:435)

```python
def cylinder_solid(name, c0, r, h, seam=True):
    top = add(c0, mul(Z, h))
    s = Solid(name, ('cyl', c0, Z, r, 0.0, h))
    vb, vt = s.v(add(c0, mul(X, r))), s.v(add(top, mul(X, r)))
    eb = s.e(s.circle(c0, Z, X, r), vb, vb)
    et = s.e(s.circle(top, Z, X, r), vt, vt)
    # The bottom is written as a plane that looks up, used the other way round.
    s.f(s.plane(c0, Z, X), False, [[(eb, False)]])
    side = s.cyl(c0, Z, X, r)
    if seam:
        es = s.seg(vb, vt)
        s.f(side, True, [[(eb, True), (es, True), (et, False), (es, False)]])
    else:
        s.f(side, True, [[(eb, True)], [(et, False)]])
    s.f(s.plane(top, Z, X), True, [[(et, True)]])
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
- [[add()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[write_assembly()_1]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Fixture_Solid_Builders