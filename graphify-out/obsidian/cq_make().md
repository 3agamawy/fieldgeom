---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L113"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# cq_make()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:113](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:113)

```python
def cq_make(kind, a, shapes):
    z, low = cq.Vector(0, 0, 1), lambda h: cq.Vector(0, 0, -h / 2)
    if kind == "box":
        return cq.Solid.makeBox(*a, cq.Vector(-a[0] / 2, -a[1] / 2, -a[2] / 2))
    if kind == "cylinder":
        return cq.Solid.makeCylinder(a[0] / 2, a[1], low(a[1]), z)
    if kind == "cone":
        return cq.Solid.makeCone(a[0] / 2, a[1] / 2, a[2], low(a[2]), z)
    if kind == "sphere":
        return cq.Solid.makeSphere(a[0] / 2, angleDegrees1=-90)
    if kind == "torus":
        return cq.Solid.makeTorus(a[0] / 2, a[1] / 2)
    assert kind == "transform", kind
    if len(a) == 3:
        return shapes[0].moved(cq.Location(cq.Vector(*a)))
    return shapes[0].moved(cq.Location(cq.Plane(origin=a[:3], xDir=a[3:6], normal=a[9:])))
```
<!-- context:end -->

## Connections
- [[cadquery]] - `calls` [EXTRACTED]
- [[prep()]] - `indirect_call` [INFERRED]
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_7]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_68