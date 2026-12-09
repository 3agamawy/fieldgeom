---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Diagnostics Test Helpers"
location: "L314"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# Where edge number ei runs on its curve.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:314-318](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:314)

```python
        """Where edge number ei runs on its curve."""
        if ei in self.ranges:
            return self.ranges[ei]
        c, v0, v1, same = self.edges[ei]
        return edge_range(self.curves[c], self.verts[v0], self.verts[v1], same, v0 == v1)
```
<!-- context:end -->

## Connections
- [[dot-range_of()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Diagnostics_Test_Helpers