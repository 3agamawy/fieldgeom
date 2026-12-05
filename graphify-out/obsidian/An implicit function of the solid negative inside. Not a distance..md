---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Generator Geometry"
location: "L190"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# An implicit function of the solid: negative inside. Not a distance.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:190-213](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:190)

```python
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
- [[tw()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Generator_Geometry