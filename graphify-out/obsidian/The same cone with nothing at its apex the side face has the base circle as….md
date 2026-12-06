---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Solid Builders"
location: "L483"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# The same cone with nothing at its apex: the side face has the base circle as…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:483-492](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:483)

```python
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
- [[cone_bare_apex_solid()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Solid_Builders