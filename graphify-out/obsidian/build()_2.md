---
source_file: "python/examples/one_of_everything.py"
type: "code"
community: "Community 47"
location: "L13"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_47
---

# build()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[one_of_everything.py]] · [python/examples/one_of_everything.py:13](vscode://file/C:/Users/3agamawy/fieldgeom/python/examples/one_of_everything.py:13)

```python
def build():
    d = shapes.Design()
    ball_size = d.param('ball "Ø" <mm>', 0.1 + 0.2)
    d.param("", 1e-300)
    ball = d.sphere(ball_size, name="ball")
    box = d.box(4, 5.5, 123456789.12345679)
    rod = d.cylinder(2, 9)
    pill = d.capsule(1.5, 4)
    tip = d.cone(3, 0, 2)
    ring = d.node("torus", (), (6, 1), suppressed=True)
    floor = d.plane(0, 0, 1, -0.25)
    moved = rod.move(-0.0, 2, 3)
    placed = pill.place((1, 2, 3), (0, 1, 0), (-1, 0, 0), (0, 0, 1))
    larger = tip.scale(2.5)
    grown = ball.offset(0.5)
    all_of_them = d.union(box, moved, placed, larger, ring)
    above_floor = all_of_them & floor
    outside_ball = ~grown
    return d, d.intersection(above_floor, outside_ball, name="everything")
```
<!-- context:end -->

## Connections
- [[dot-box()_6]] - `calls` [INFERRED]
- [[dot-capsule()]] - `calls` [INFERRED]
- [[dot-cone()]] - `calls` [INFERRED]
- [[dot-cylinder()]] - `calls` [INFERRED]
- [[dot-intersection()]] - `calls` [INFERRED]
- [[dot-move()_1]] - `calls` [INFERRED]
- [[dot-node()_2]] - `calls` [INFERRED]
- [[dot-offset()_3]] - `calls` [INFERRED]
- [[dot-param()_1]] - `calls` [INFERRED]
- [[dot-place()_4]] - `calls` [INFERRED]
- [[dot-plane()]] - `calls` [INFERRED]
- [[dot-scale()_1]] - `calls` [INFERRED]
- [[dot-sphere()]] - `calls` [INFERRED]
- [[dot-union()]] - `calls` [INFERRED]
- [[Design_2]] - `calls` [EXTRACTED]
- [[one_of_everything.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_47