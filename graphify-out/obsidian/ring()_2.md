---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 90"
location: "L742"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_90
---

# ring()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:742](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:742)

```python
    def ring(c, r):
        v = s.v(add(c, mul(X, r)))
        return s.e(s.circle(c, Z, X, r), v, v), v
```
<!-- context:end -->

## Connections
- [[add()_3]] - `calls` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[plate_features_solid()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_90