---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# div()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:38](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:38)

```python
def div(a, s):
    return (a[0] / s, a[1] / s, a[2] / s)
```
<!-- context:end -->

## Connections
- [[circle_as_spline()]] - `calls` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[fitted_closed_spline()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[make_frame()_1]] - `calls` [EXTRACTED]
- [[spline_point()]] - `calls` [EXTRACTED]
- [[surf_project()]] - `calls` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers