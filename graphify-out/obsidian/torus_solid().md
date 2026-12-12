---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L580"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# torus_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:580](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:580)

```python
def torus_solid(name, c, big, small):
    s = Solid(name, ('torus', c, Z, big, small))
    v = s.v(add(c, mul(X, big + small)))
    ea = s.e(s.circle(c, Z, X, big + small), v, v)
    eb = s.e(s.circle(add(c, mul(X, big)), neg(Y), X, small), v, v)
    s.f(s.torus(c, Z, X, big, small), True, [[(ea, True), (eb, True), (ea, False), (eb, False)]])
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()_1]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-torus()_1]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[Solid_3]] - `calls` [EXTRACTED]
- [[add()_3]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[write_parts()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23