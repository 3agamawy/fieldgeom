---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L277"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# .all_shells()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:277](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:277)

```python
    def all_shells(self):
        return self.shells if self.shells else [(list(range(len(self.faces))), False)]
```
<!-- context:end -->

## Connections
- [[Solid_2]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders