---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 377"
location: "L350"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_377
---

# .ends()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:350](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:350)

```python
    def ends(self, coedge):
        """Start and end vertex of one use of an edge."""
        e, fwd = coedge
        _, v0, v1, _ = self.edges[e]
        return (v0, v1) if fwd else (v1, v0)
```
<!-- context:end -->

## Connections
- [[Solid_3]] - `method` [EXTRACTED]
- [[Start and end vertex of one use of an edge.]] - `rationale_for` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_377