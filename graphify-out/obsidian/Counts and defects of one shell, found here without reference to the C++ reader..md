---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Expected Geometry Data"
location: "L364"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# Counts and defects of one shell, found here without reference to the C++ reader.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:364-367](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:364)

```python
    """Counts and defects of one shell, found here without reference to the C++ reader."""
    uses = {}
    verts, loops, open_loops = set(), 0, 0
    parent = {f: f for f in faces}
```
<!-- context:end -->

## Connections
- [[shell_stats()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Expected_Geometry_Data