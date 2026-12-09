---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Diagnostics Test Helpers"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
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
- [[dot-__init__()_10]] - `calls` [EXTRACTED]
- [[The same arithmetic, in the same order, as fgmake_frame (origin, x, y, z).]] - `rationale_for` [EXTRACTED]
- [[cross()_5]] - `calls` [EXTRACTED]
- [[div()]] - `calls` [EXTRACTED]
- [[dot()_6]] - `calls` [EXTRACTED]
- [[frame_of()_3]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[mul()]] - `calls` [EXTRACTED]
- [[norm()_4]] - `calls` [EXTRACTED]
- [[place()_4]] - `calls` [EXTRACTED]
- [[sub()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers