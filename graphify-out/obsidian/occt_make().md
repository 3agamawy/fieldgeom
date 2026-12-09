---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# occt_make()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:78](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:78)

```python
def occt_make(kind, a, shapes):
    down = lambda h: gp_Ax2(gp_Pnt(0, 0, -h / 2), gp_Dir(0, 0, 1))
    if kind == "box":
        return BRepPrimAPI_MakeBox(gp_Pnt(-a[0] / 2, -a[1] / 2, -a[2] / 2), *a).Shape()
    if kind == "cylinder":
        return BRepPrimAPI_MakeCylinder(down(a[1]), a[0] / 2, a[1]).Shape()
    if kind == "cone":
        return BRepPrimAPI_MakeCone(down(a[2]), a[0] / 2, a[1] / 2, a[2]).Shape()
    if kind == "sphere":
        return BRepPrimAPI_MakeSphere(a[0] / 2).Shape()
    if kind == "torus":
        return BRepPrimAPI_MakeTorus(a[0] / 2, a[1] / 2).Shape()
    assert kind == "transform", kind
    t = gp_Trsf()
    if len(a) == 3:
        a = a + [1, 0, 0, 0, 1, 0, 0, 0, 1]
    t.SetTransformation(gp_Ax3(gp_Pnt(*a[:3]), gp_Dir(*a[9:]), gp_Dir(*a[3:6])), gp_Ax3())
    return shapes[0].Moved(TopLoc_Location(t))
```
<!-- context:end -->

## Connections
- [[race.py]] - `contains` [EXTRACTED]
- [[run()_7]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_68