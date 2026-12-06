---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Diagnostics Test Helpers"
location: "L151"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# By the conventions of brep/model.h. A hyperbola has the parameter tanh(u / 2).

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:151-166](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:151)

```python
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
- [[curve_point()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostics_Test_Helpers