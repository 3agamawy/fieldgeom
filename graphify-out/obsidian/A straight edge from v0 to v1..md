---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Solid Builders"
location: "L270"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# A straight edge from v0 to v1.

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:270-271](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:270)

```python
        """A straight edge from v0 to v1."""
        return self.e(self.line(self.verts[v0], unit(sub(self.verts[v1], self.verts[v0]))), v0, v1)
```
<!-- context:end -->

## Connections
- [[dot-seg()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Solid_Builders