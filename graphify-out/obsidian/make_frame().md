---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# make_frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:62](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:62)

```python
def make_frame(o, axis, ref):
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
- [[dot-__init__()_1]] - `calls` [EXTRACTED]
- [[The same arithmetic, in the same order, as fgmake_frame (origin, x, y, z).]] - `rationale_for` [EXTRACTED]
- [[cross()_1]] - `calls` [EXTRACTED]
- [[div()]] - `calls` [EXTRACTED]
- [[dot()]] - `calls` [EXTRACTED]
- [[frame_of()_1]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[place()_1]] - `calls` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry