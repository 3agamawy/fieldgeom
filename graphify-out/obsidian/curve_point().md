---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L150"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# curve_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:150](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:150)

```python
def curve_point(c, t):
    """By the conventions of brep/model.h. A hyperbola has the parameter tanh(u / 2)."""
    if c.kind == 'b_spline':
        return spline_point(c.data, t)
    o, x, y, _ = c.frame
    if c.kind == 'line':
        return add(o, mul(x, t))
    if c.kind == 'hyperbola':
        a, b = c.params
        return add(o, add(mul(x, a * (1.0 + t * t) / (1.0 - t * t)),
                          mul(y, 2.0 * b * t / (1.0 - t * t))))
    if c.kind == 'parabola':
        f = c.params[0]
        return add(o, add(mul(x, f * t * t), mul(y, 2.0 * f * t)))
    a = c.params[0]
    b = c.params[1] if c.kind == 'ellipse' else a
    return add(o, add(mul(x, a * math.cos(t)), mul(y, b * math.sin(t))))
```
<!-- context:end -->

## Connections
- [[By the conventions of brepmodel.h. A hyperbola has the parameter tanh(u  2).]] - `rationale_for` [EXTRACTED]
- [[add()_1]] - `calls` [EXTRACTED]
- [[check_solid()]] - `calls` [EXTRACTED]
- [[curve_tangent()]] - `calls` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[spline_point()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers