---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L453"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# frustum_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:453](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:453)

```python
def frustum_solid(name, c0, r0, r1, h):
    top = add(c0, mul(Z, h))
    tan_a = (r1 - r0) / h
    s = Solid(name, ('cone', c0, Z, r0, tan_a, 0.0, h))
    vb, vt = s.v(add(c0, mul(X, r0))), s.v(add(top, mul(X, r1)))
    eb = s.e(s.circle(c0, Z, X, r0), vb, vb)
    et = s.e(s.circle(top, Z, X, r1), vt, vt)
    es = s.seg(vb, vt)
    s.f(s.plane(c0, neg(Z), X), True, [[(eb, False)]])
    s.f(s.cone(c0, Z, X, r0, math.atan(tan_a)), True,
        [[(eb, True), (es, True), (et, False), (es, False)]])
    s.f(s.plane(top, Z, X), True, [[(et, True)]])
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [INFERRED]
- [[dot-cone()]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-plane()]] - `calls` [INFERRED]
- [[dot-seg()]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[Solid_1]] - `calls` [EXTRACTED]
- [[add()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[write_assembly()_1]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders