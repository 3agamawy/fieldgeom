---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Assembly Reader"
location: "L259"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Assembly_Reader
---

# .sphere()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:259](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:259)

```python
    def sphere(self, c, axis, ref, r):
        return self._s(Geo('sphere', c, axis, ref, (r,)))
```
<!-- context:end -->

## Connections
- [[dot-_s()]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[Solid_2]] - `method` [EXTRACTED]
- [[sphere_cap_solid()]] - `calls` [INFERRED]
- [[sphere_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Assembly_Reader