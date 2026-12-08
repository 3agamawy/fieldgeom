---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L181"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# curve_param()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:181](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:181)

```python
def curve_param(c, p):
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
- [[The parameter of the curve point nearest to p, by the conventions of…]] - `rationale_for` [EXTRACTED]
- [[dot()_3]] - `calls` [EXTRACTED]
- [[edge_range()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers