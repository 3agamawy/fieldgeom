---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L197"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# edge_range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:197](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:197)

```python
def edge_range(c, p0, p1, same, closed):
    t0 = curve_param(c, p0)
    if c.kind in ('line', 'hyperbola', 'parabola'):
        return t0, curve_param(c, p1)
    if closed:
        return t0, t0 + (2 * PI if same else -2 * PI)
    t1 = curve_param(c, p1)
    if same:
        while t1 <= t0:
            t1 += 2 * PI
    else:
        while t1 >= t0:
            t1 -= 2 * PI
    return t0, t1
```
<!-- context:end -->

## Connections
- [[dot-range_of()]] - `calls` [EXTRACTED]
- [[curve_param()]] - `calls` [EXTRACTED]
- [[emit_solid()]] - `indirect_call` [INFERRED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers