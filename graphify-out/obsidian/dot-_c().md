---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L232"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# ._c()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:232](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:232)

```python
    def _c(self, g):
        self.curves.append(g)
        return len(self.curves) - 1
```
<!-- context:end -->

## Connections
- [[dot-circle()]] - `calls` [EXTRACTED]
- [[dot-ellipse()]] - `calls` [EXTRACTED]
- [[dot-line()]] - `calls` [EXTRACTED]
- [[Solid_1]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders