---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 90"
location: "L858"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_90
---

# box_void_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:858](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:858)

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
- [[add()_3]] - `calls` [EXTRACTED]
- [[box_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[sub()_1]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_90