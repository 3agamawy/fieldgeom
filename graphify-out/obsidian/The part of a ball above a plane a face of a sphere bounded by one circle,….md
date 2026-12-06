---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Solid Builders"
location: "L632"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# The part of a ball above a plane: a face of a sphere bounded by one circle,…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:632-641](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:632)

```python
    """The part of a ball above a plane: a face of a sphere bounded by one circle, with no seam."""
    c, r, d = (3.0, -2.0, 1.0), 10.0, 6.0
    rc = math.sqrt(r * r - d * d)  # 8
    pc = add(c, mul(Z, d))
    s = Solid(name, ('i', ('sphere', c, r), ('half', pc, neg(Z))))
    v = s.v(add(pc, mul(X, rc)))
    e = s.e(s.circle(pc, Z, X, rc), v, v)
    s.f(s.sphere(c, Z, X, r), True, [[(e, True)]])
    s.f(s.plane(pc, neg(Z), X), True, [[(e, False)]])
    return s
```
<!-- context:end -->

## Connections
- [[sphere_cap_solid()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Solid_Builders