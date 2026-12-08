---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L347"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# .all_shells()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:347](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:347)

```python
    def all_shells(self):
        return self.shells if self.shells else [(list(range(len(self.faces))), False)]
```
<!-- context:end -->

## Connections
- [[Solid_3]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23