---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L481"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# sphere_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:481](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:481)

```python
def sphere_solid(name, c, r, vertex_loop=False):
    s = Solid(name, ('sphere', c, r))
    vn = s.v(add(c, mul(Z, r)))
    if vertex_loop:
        f = s.f(s.sphere(c, Z, X, r), True, [('v', vn)])
        s.surfs[s.faces[f][0]].omit = 'both'
        return s
    vs = s.v(sub(c, mul(Z, r)))
    es = s.e(s.circle(c, neg(Y), X, r), vs, vn)  # the meridian in the xz plane, south to north
    s.f(s.sphere(c, Z, X, r), True, [[(es, True), (es, False)]])
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-sphere()]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[Solid_1]] - `calls` [EXTRACTED]
- [[add()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders