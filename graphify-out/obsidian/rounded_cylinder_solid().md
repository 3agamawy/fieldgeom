---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L520"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Solid_Builders
---

# rounded_cylinder_solid()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:520](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:520)

```python
def rounded_cylinder_solid(name, rc, h, rho):
    mid, top = (0.0, 0.0, h - rho), (0.0, 0.0, h)
    o = (0.0, 0.0, 0.0)
    s = Solid(name, ('u', ('cyl', o, Z, rc, 0.0, h - rho), ('cyl', o, Z, rc - rho, 0.0, h),
                     ('torus', mid, Z, rc - rho, rho)))
    v0, v1, v2 = s.v((rc, 0.0, 0.0)), s.v((rc, 0.0, h - rho)), s.v((rc - rho, 0.0, h))
    eb = s.e(s.circle(o, Z, X, rc), v0, v0)
    em = s.e(s.circle(mid, Z, X, rc), v1, v1)
    et = s.e(s.circle(top, Z, X, rc - rho), v2, v2)
    s1 = s.seg(v0, v1)
    s2 = s.e(s.circle((rc - rho, 0.0, h - rho), neg(Y), X, rho), v1, v2)  # a quarter circle
    s.f(s.plane(o, neg(Z), X), True, [[(eb, False)]])
    s.f(s.cyl(o, Z, X, rc), True, [[(eb, True), (s1, True), (em, False), (s1, False)]])
    s.f(s.torus(mid, Z, X, rc - rho, rho), True,
        [[(em, True), (s2, True), (et, False), (s2, False)]])
    s.f(s.plane(top, Z, X), True, [[(et, True)]])
    return s
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [INFERRED]
- [[dot-cyl()]] - `calls` [INFERRED]
- [[dot-e()]] - `calls` [INFERRED]
- [[dot-f()]] - `calls` [INFERRED]
- [[dot-plane()]] - `calls` [INFERRED]
- [[dot-seg()]] - `calls` [INFERRED]
- [[dot-torus()]] - `calls` [INFERRED]
- [[dot-v()]] - `calls` [INFERRED]
- [[Solid_2]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[neg()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Fixture_Solid_Builders