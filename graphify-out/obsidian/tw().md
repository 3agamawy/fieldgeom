---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L189"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# tw()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:189](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:189)

```python
# ------------------------------------------------- the same solid as a Boolean expression ("twin")
def tw(t, p):
    """An implicit function of the solid: negative inside. Not a distance."""
    k = t[0]
    if k == 'box':
        return max(max(t[1][i] - p[i], p[i] - t[2][i]) for i in range(3))
    if k == 'half':
        return dot(sub(p, t[1]), t[2])
    if k == 'sphere':
        return norm(sub(p, t[1])) - t[2]
    if k in ('cyl', 'cone', 'torus'):
        d = sub(p, t[1])
        h = dot(d, t[2])
        rho = norm(sub(d, mul(t[2], h)))
        if k == 'cyl':
            return max(rho - t[3], t[4] - h, h - t[5])
        if k == 'cone':
            return max(rho - (t[3] + h * t[4]), t[5] - h, h - t[6])
        return math.sqrt((rho - t[3]) ** 2 + h * h) - t[4]
    if k == 'u':
        return min(tw(c, p) for c in t[1:])
    if k == 'i':
        return max(tw(c, p) for c in t[1:])
    if k == 'd':
        return max(tw(t[1], p), -tw(t[2], p))
    raise ValueError(k)
```
<!-- context:end -->

## Connections
- [[An implicit function of the solid negative inside. Not a distance.]] - `rationale_for` [EXTRACTED]
- [[check_solid()]] - `calls` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]
- [[tw()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry