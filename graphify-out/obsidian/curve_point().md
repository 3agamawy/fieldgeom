---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L116"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# curve_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:116](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:116)

```python
def curve_point(c, t):
    o, x, y, _ = c.frame
    if c.kind == 'line':
        return add(o, mul(x, t))
    a = c.params[0]
    b = c.params[1] if c.kind == 'ellipse' else a
    return add(o, add(mul(x, a * math.cos(t)), mul(y, b * math.sin(t))))
```
<!-- context:end -->

## Connections
- [[add()]] - `calls` [EXTRACTED]
- [[check_solid()]] - `calls` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry