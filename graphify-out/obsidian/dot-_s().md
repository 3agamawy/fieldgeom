---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L237"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# ._s()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:237](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:237)

```python
    def _s(self, g):
        self.surfs.append(g)
        return len(self.surfs) - 1
```
<!-- context:end -->

## Connections
- [[dot-cone()]] - `calls` [EXTRACTED]
- [[dot-cyl()]] - `calls` [EXTRACTED]
- [[dot-plane()]] - `calls` [EXTRACTED]
- [[dot-sphere()]] - `calls` [EXTRACTED]
- [[dot-torus()]] - `calls` [EXTRACTED]
- [[Solid_2]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders