---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 150"
location: "L834"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_150
---

# slope()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:834](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:834)

```python
        def slope(a, side=side):
            c, sn = math.cos(2 * PI * a), math.sin(2 * PI * a)
            x = side * small * small * c * sn / math.sqrt(big * big - small * small * c * c)
            return mul((x, -small * sn, small * c), 2 * PI)
```
<!-- context:end -->

## Connections
- [[cross_hole_solid()]] - `indirect_call` [INFERRED]
- [[mul()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_150