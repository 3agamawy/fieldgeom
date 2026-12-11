---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L291"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# ._s()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:291](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:291)

```python
    def _s(self, g):
        self.surfs.append(g)
        return len(self.surfs) - 1
```
<!-- context:end -->

## Connections
- [[dot-cone()_1]] - `calls` [EXTRACTED]
- [[dot-cyl()]] - `calls` [EXTRACTED]
- [[dot-plane()_1]] - `calls` [EXTRACTED]
- [[dot-sphere()_1]] - `calls` [EXTRACTED]
- [[dot-torus()_1]] - `calls` [EXTRACTED]
- [[Solid_3]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23