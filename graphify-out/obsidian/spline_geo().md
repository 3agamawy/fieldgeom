---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# spline_geo()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:117](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:117)

```python
def spline_geo(degree, points, weights, knots):
    g = Geo('b_spline', (0.0, 0.0, 0.0), Z, X)
    g.data = (degree, [tuple(float(c) for c in p) for p in points], weights, knots)
    return g
```
<!-- context:end -->

## Connections
- [[dot-spline()_1]] - `calls` [EXTRACTED]
- [[Geo]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23