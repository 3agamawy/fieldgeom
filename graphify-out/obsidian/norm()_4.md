---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 90"
location: "L54"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_90
---

# norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:54](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:54)

```python
def norm(a):
    return math.sqrt(dot(a, a))
```
<!-- context:end -->

## Connections
- [[check_solid()]] - `calls` [EXTRACTED]
- [[dot()_7]] - `calls` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[make_frame()_1]] - `calls` [EXTRACTED]
- [[math]] - `calls` [EXTRACTED]
- [[point_line_distance()]] - `calls` [EXTRACTED]
- [[surf_project()]] - `calls` [EXTRACTED]
- [[tw()]] - `calls` [EXTRACTED]
- [[unit()_13]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_90