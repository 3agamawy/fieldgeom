---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L1137"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# point_line_distance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1137](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1137)

```python
def point_line_distance(p, a, d):
    v = sub(p, a)
    return norm(sub(v, mul(d, dot(v, d))))
```
<!-- context:end -->

## Connections
- [[dot()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry