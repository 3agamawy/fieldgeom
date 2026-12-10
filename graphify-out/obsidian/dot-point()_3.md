---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 235"
location: "L1024"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_235
---

# .point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1024](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1024)

```python
    # -- small entities
    def point(self, p, scale=1.0):
        return self.add("CARTESIAN_POINT('',(%s,%s,%s))" % tuple(real(c / scale) for c in p))
```
<!-- context:end -->

## Connections
- [[dot-add()_18]] - `calls` [EXTRACTED]
- [[dot-placement()]] - `calls` [EXTRACTED]
- [[Writer_1]] - `method` [EXTRACTED]
- [[cross_hole_solid()]] - `indirect_call` [INFERRED]
- [[real()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_235