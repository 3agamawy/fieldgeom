---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L152"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# occt_ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:152](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:152)

```python
def occt_ask(shape, points):
    # Against the faces: to a solid, the distance of a point inside it is 0.
    faces = TopoDS_Compound()
    builder = BRep_Builder()
    builder.MakeCompound(faces)
    for f in parts_of(shape, TopAbs_FACE):
        builder.Add(faces, f)
    side = BRepClass3d_SolidClassifier(parts_of(shape, TopAbs_SOLID)[0])
    far = BRepExtrema_DistShapeShape()
    far.LoadS1(faces)
    out = []
    for p in points:
        q = gp_Pnt(*p)
        far.LoadS2(BRepBuilderAPI_MakeVertex(q).Vertex())
        far.Perform()
        side.Perform(q, 1e-7)
        out.append(-far.Value() if side.State() == TopAbs_IN else far.Value())
    return out
```
<!-- context:end -->

## Connections
- [[parts_of()]] - `calls` [EXTRACTED]
- [[race.py]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68