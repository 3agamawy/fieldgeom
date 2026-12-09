---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 232"
location: "L1321"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# .expected_part()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1321](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1321)

```python
    def expected_part(self, measured=-1.0):
        return dict(name=self.name, length=self.u.len, angle=self.u.ang, stated=self.stated,
                    measured=measured, solids=[xp for (_, xp) in self.solids])
```
<!-- context:end -->

## Connections
- [[Shape_3]] - `method` [EXTRACTED]
- [[single()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_232