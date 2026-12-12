---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L981"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:981](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:981)

```python
        def point(a, side=side):
            c, sn = math.cos(2 * PI * a), math.sin(2 * PI * a)
            return (side * math.sqrt(big * big - small * small * c * c), small * c, small * sn)
```
<!-- context:end -->

## Connections
- [[cross_hole_solid()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23