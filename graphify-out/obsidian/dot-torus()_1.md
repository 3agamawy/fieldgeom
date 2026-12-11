---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L332"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# .torus()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:332](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:332)

```python
    def torus(self, c, axis, ref, big, small):
        return self._s(Geo('torus', c, axis, ref, (big, small)))
```
<!-- context:end -->

## Connections
- [[dot-_s()]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[Solid_3]] - `method` [EXTRACTED]
- [[rounded_cylinder_solid()]] - `calls` [INFERRED]
- [[torus_piece_solid()]] - `calls` [INFERRED]
- [[torus_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_23