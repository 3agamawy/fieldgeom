---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L326"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_23
---

# .cone()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:326](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:326)

```python
    def cone(self, o, axis, ref, r, a):
        return self._s(Geo('cone', o, axis, ref, (r, a)))
```
<!-- context:end -->

## Connections
- [[dot-_s()]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[Solid_3]] - `method` [EXTRACTED]
- [[cone_apex_solid()]] - `calls` [INFERRED]
- [[cone_bare_apex_solid()]] - `calls` [INFERRED]
- [[cut_cone_solid()]] - `calls` [INFERRED]
- [[frustum_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_23