---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Shell Emission"
location: "L294"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# Counts and defects of one shell, found here without reference to the C++ reader.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:294-297](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:294)

```python
    """Counts and defects of one shell, found here without reference to the C++ reader."""
    uses = {}
    verts, loops, open_loops = set(), 0, 0
    parent = {f: f for f in faces}
```
<!-- context:end -->

## Connections
- [[shell_stats()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Shell_Emission