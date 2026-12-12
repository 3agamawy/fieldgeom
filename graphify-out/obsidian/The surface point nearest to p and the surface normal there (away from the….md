---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Community 90"
location: "L214"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_90
---

# The surface point nearest to p and the surface normal there (away from the…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:214-237](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:214)

```python
    """The surface point nearest to p and the surface normal there (away from the axis)."""
    o, x, y, z = s.frame
    d = sub(p, o)
    h = dot(d, z)
    if s.kind == 'plane':
        return sub(p, mul(z, h)), z
    if s.kind == 'sphere':
        u = unit(d)
        return add(o, mul(u, s.params[0])), u
    radial = sub(d, mul(z, h))
    rho = norm(radial)
    u = div(radial, rho) if rho > 0.0 else x  # on the axis: the apex of a cone, from any side
    if s.kind == 'cylinder':
        return add(o, add(mul(z, h), mul(u, s.params[0]))), u
    if s.kind == 'cone':
        r, a = s.params
        t = (rho - r) * math.sin(a) + h * math.cos(a)
        q = add(o, add(mul(z, t * math.cos(a)), mul(u, r + t * math.sin(a))))
        return q, sub(mul(u, math.cos(a)), mul(z, math.sin(a)))
    if s.kind == 'torus':
        cc = add(o, mul(u, s.params[0]))
        w = unit(sub(p, cc))
        return add(cc, mul(w, s.params[1])), w
    raise ValueError(s.kind)
```
<!-- context:end -->

## Connections
- [[surf_project()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_90