---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Diagnostics Test Helpers"
location: "L86"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# The transform "first b, then a".

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:86-87](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:86)

```python
    """The transform "first b, then a"."""
    return (to_world(a, b[0]), rotate(a, b[1]), rotate(a, b[2]), rotate(a, b[3]))
```
<!-- context:end -->

## Connections
- [[compose()_1]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostics_Test_Helpers