---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Generator Geometry"
location: "L135"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# The parameter of the curve point nearest to p, by the conventions of…

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:135-142](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:135)

```python
    """The parameter of the curve point nearest to p, by the conventions of brep/model.h."""
    o, x, y, _ = c.frame
    d = sub(p, o)
    if c.kind == 'line':
        return dot(d, x)
    a = c.params[0]
    b = c.params[1] if c.kind == 'ellipse' else a
    return math.atan2(dot(d, y) / b, dot(d, x) / a)
```
<!-- context:end -->

## Connections
- [[curve_param()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Generator_Geometry