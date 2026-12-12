---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Community 458"
location: "L351"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_458
---

# Start and end vertex of one use of an edge.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:351-354](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:351)

```python
        """Start and end vertex of one use of an edge."""
        e, fwd = coedge
        _, v0, v1, _ = self.edges[e]
        return (v0, v1) if fwd else (v1, v0)
```
<!-- context:end -->

## Connections
- [[dot-ends()_1]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_458