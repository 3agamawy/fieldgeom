---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# compose()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:85](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:85)

```python
def compose(a, b):
    """The transform "first b, then a"."""
    return (to_world(a, b[0]), rotate(a, b[1]), rotate(a, b[2]), rotate(a, b[3]))
```
<!-- context:end -->

## Connections
- [[The transform first b, then a.]] - `rationale_for` [EXTRACTED]
- [[expand()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[place()_2]] - `calls` [EXTRACTED]
- [[rotate()_1]] - `calls` [EXTRACTED]
- [[to_world()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers