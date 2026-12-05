---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Solid Builders"
location: "L280"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# Start and end vertex of one use of an edge.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:280-283](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:280)

```python
        """Start and end vertex of one use of an edge."""
        e, fwd = coedge
        _, v0, v1, _ = self.edges[e]
        return (v0, v1) if fwd else (v1, v0)
```
<!-- context:end -->

## Connections
- [[dot-ends()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Solid_Builders