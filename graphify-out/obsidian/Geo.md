---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Community 23"
location: "L97"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_23
---

# Geo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:97](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:97)

```python
# ------------------------------------------------------------------------------------- geometry
class Geo:
    """A curve or a surface in millimetres: kind, placement and parameters.

    `kind` is what the solid really is. `written` says how the file states it when that differs
    (a plane written as a B-spline surface, say), and `omit` which placement directions the file
    leaves out.
    """

    def __init__(self, kind, o, axis, ref, params=()):
        self.kind, self.o, self.axis, self.ref = kind, o, axis, ref
        self.params = tuple(float(p) for p in params)
        self.written = None
        self.omit = ''
        self.data = None  # a B-spline curve: (degree, points, weights or None, knots)
        if kind == 'line':
            self.frame = (o, unit(axis), None, None)
        else:
            self.frame = make_frame(o, axis, ref)
```
<!-- context:end -->

## Connections
- [[dot-__init__()_14]] - `method` [EXTRACTED]
- [[dot-circle()_1]] - `calls` [EXTRACTED]
- [[dot-cone()_1]] - `calls` [EXTRACTED]
- [[dot-cyl()]] - `calls` [EXTRACTED]
- [[dot-ellipse()]] - `calls` [EXTRACTED]
- [[dot-hyperbola()]] - `calls` [EXTRACTED]
- [[dot-line()_2]] - `calls` [EXTRACTED]
- [[dot-parabola()]] - `calls` [EXTRACTED]
- [[dot-plane()_1]] - `calls` [EXTRACTED]
- [[dot-sphere()_1]] - `calls` [EXTRACTED]
- [[dot-torus()_1]] - `calls` [EXTRACTED]
- [[A curve or a surface in millimetres kind, placement and parameters. `kind` is…]] - `rationale_for` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[spline_geo()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_23