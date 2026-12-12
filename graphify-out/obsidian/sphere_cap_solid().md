---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L886"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# sphere_cap_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:886](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:886)

```python
def sphere_cap_solid(name):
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
- [[dot-circle()_1]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-plane()_1]] - `calls` [INFERRED]
- [[dot-sphere()_1]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[Solid_3]] - `calls` [EXTRACTED]
- [[The part of a ball above a plane a face of a sphere bounded by one circle,…]] - `rationale_for` [EXTRACTED]
- [[add()_3]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23