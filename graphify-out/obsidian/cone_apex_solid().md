---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L468"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# cone_apex_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:468](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:468)

```python
def cone_apex_solid(name, c0, r0, h):
    apex = add(c0, mul(Z, h))
    tan_a = r0 / h
    # Seen along its own axis, which points down, the cone widens.
    s = Solid(name, ('cone', c0, neg(Z), r0, tan_a, -h, 0.0))
    vb, va = s.v(add(c0, mul(X, r0))), s.v(apex)
    eb = s.e(s.circle(c0, Z, X, r0), vb, vb)
    es = s.seg(vb, va)
    s.f(s.plane(c0, neg(Z), X), True, [[(eb, False)]])
    s.f(s.cone(c0, neg(Z), X, r0, math.atan(tan_a)), True, [[(eb, True), (es, True), (es, False)]])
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
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders