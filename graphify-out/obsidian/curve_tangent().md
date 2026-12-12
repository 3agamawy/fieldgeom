---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 90"
location: "L169"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_90
---

# curve_tangent()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:169](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:169)

```python
def curve_tangent(c, t):
    o, x, y, _ = c.frame
    if c.kind == 'line':
        return x
    if c.kind in ('b_spline', 'hyperbola', 'parabola'):
        h = 1e-6
        return unit(sub(curve_point(c, t + h), curve_point(c, t - h)))
    a = c.params[0]
    b = c.params[1] if c.kind == 'ellipse' else a
    return unit(add(mul(x, -a * math.sin(t)), mul(y, b * math.cos(t))))
```
<!-- context:end -->

## Connections
- [[add()_3]] - `calls` [EXTRACTED]
- [[check_solid()]] - `calls` [EXTRACTED]
- [[curve_point()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[sub()_1]] - `calls` [EXTRACTED]
- [[unit()_13]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_90