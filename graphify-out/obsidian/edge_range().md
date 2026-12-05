---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# edge_range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:145](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:145)

```python
def edge_range(c, p0, p1, same, closed):
    t0 = curve_param(c, p0)
    if c.kind == 'line':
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
- [[check_solid()]] - `calls` [EXTRACTED]
- [[curve_param()]] - `calls` [EXTRACTED]
- [[emit_solid()]] - `indirect_call` [INFERRED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry