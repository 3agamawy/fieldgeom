---
source_file: "tools/gen_step_fixtures.py"
type: "rationale"
community: "Fixture Generator Geometry"
location: "L63"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# The same arithmetic, in the same order, as fg::make_frame: (origin, x, y, z).

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

From [[gen_step_fixtures.py|tools/gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:63-69](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:63)

```python
    """The same arithmetic, in the same order, as fg::make_frame: (origin, x, y, z)."""
    z = div(axis, norm(axis))
    r = div(ref, norm(ref))
    c = dot(z, r)
    xr = sub(r, mul(z, c))
    x = div(xr, norm(xr))
    return (o, x, cross(z, x), z)
```
<!-- context:end -->

## Connections
- [[make_frame()]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Fixture_Generator_Geometry