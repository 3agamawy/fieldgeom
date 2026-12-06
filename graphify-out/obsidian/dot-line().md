---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L240"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# .line()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:240](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:240)

```python
    def line(self, p, d):
        return self._c(Geo('line', p, d, None))
```
<!-- context:end -->

## Connections
- [[dot-_c()]] - `calls` [EXTRACTED]
- [[dot-seg()]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[Solid_2]] - `method` [EXTRACTED]
- [[box_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders