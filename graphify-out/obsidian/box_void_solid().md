---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L606"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# box_void_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:606](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:606)

```python
def box_void_solid(name):
    lo, hi, c, r = (0.0, 0.0, 0.0), (30.0, 30.0, 30.0), (15.0, 15.0, 15.0), 8.0
    s = box_solid(name, lo, hi)
    s.twin = ('d', ('box', lo, hi), ('sphere', c, r))
    vs, vn = s.v(sub(c, mul(Z, r))), s.v(add(c, mul(Z, r)))
    es = s.e(s.circle(c, neg(Y), X, r), vs, vn)
    f = s.f(s.sphere(c, Z, X, r), False, [[(es, True), (es, False)]])
    s.shells = [(list(range(6)), False), ([f], True)]
    return s
```
<!-- context:end -->

## Connections
- [[add()]] - `calls` [EXTRACTED]
- [[box_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry