---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L256"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# .cone()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:256](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:256)

```python
    def cone(self, o, axis, ref, r, a):
        return self._s(Geo('cone', o, axis, ref, (r, a)))
```
<!-- context:end -->

## Connections
- [[dot-_s()]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[Solid_2]] - `method` [EXTRACTED]
- [[cone_apex_solid()]] - `calls` [INFERRED]
- [[cone_bare_apex_solid()]] - `calls` [INFERRED]
- [[frustum_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders