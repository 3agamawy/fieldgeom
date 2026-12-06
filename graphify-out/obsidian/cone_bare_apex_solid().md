---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L482"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# cone_bare_apex_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:482](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:482)

```python
def cone_bare_apex_solid(name, c0, r0, h):
    """The same cone with nothing at its apex: the side face has the base circle as its only
    boundary and runs up to the apex. Some exporters write a cone this way."""
    tan_a = r0 / h
    s = Solid(name, ('cone', c0, neg(Z), r0, tan_a, -h, 0.0))
    vb = s.v(add(c0, mul(X, r0)))
    eb = s.e(s.circle(c0, Z, X, r0), vb, vb)
    s.f(s.plane(c0, neg(Z), X), True, [[(eb, False)]])
    s.f(s.cone(c0, neg(Z), X, r0, math.atan(tan_a)), True, [[(eb, True)]])
    s.tips.append(add(c0, mul(Z, h)))
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [INFERRED]
- [[dot-cone()]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-plane()]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[Solid_2]] - `calls` [EXTRACTED]
- [[The same cone with nothing at its apex the side face has the base circle as…]] - `rationale_for` [EXTRACTED]
- [[add()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders