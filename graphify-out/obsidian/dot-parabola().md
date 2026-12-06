---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L307"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# .parabola()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:307](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:307)

```python
    def parabola(self, c, axis, ref, focal):
        return self._c(Geo('parabola', c, axis, ref, (focal,)))
```
<!-- context:end -->

## Connections
- [[dot-_c()]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[Solid_2]] - `method` [EXTRACTED]
- [[cut_cone_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_23