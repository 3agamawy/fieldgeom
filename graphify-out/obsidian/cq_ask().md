---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L172"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# cq_ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:172](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:172)

```python
def cq_ask(shape, points):
    solid = cq.Shape.cast(parts_of(shape, TopAbs_SOLID)[0])
    faces = cq.Compound.makeCompound(solid.Faces())
    out = []
    for p in points:
        d = faces.distance(cq.Vertex.makeVertex(*p))
        out.append(-d if solid.isInside(cq.Vector(*p), 1e-7) else d)
    return out
```
<!-- context:end -->

## Connections
- [[cadquery]] - `calls` [EXTRACTED]
- [[parts_of()]] - `calls` [EXTRACTED]
- [[race.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68