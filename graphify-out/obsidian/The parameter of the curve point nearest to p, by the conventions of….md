---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Diagnostics Test Helpers"
location: "L182"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# The parameter of the curve point nearest to p, by the conventions of…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:182-194](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:182)

```python
    """The parameter of the curve point nearest to p, by the conventions of brep/model.h."""
    o, x, y, _ = c.frame
    d = sub(p, o)
    if c.kind == 'line':
        return dot(d, x)
    if c.kind == 'hyperbola':
        s = dot(d, y) / c.params[1]
        return s / (1.0 + math.sqrt(1.0 + s * s))
    if c.kind == 'parabola':
        return dot(d, y) / (2.0 * c.params[0])
    a = c.params[0]
    b = c.params[1] if c.kind == 'ellipse' else a
    return math.atan2(dot(d, y) / b, dot(d, x) / a)
```
<!-- context:end -->

## Connections
- [[curve_param()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostics_Test_Helpers