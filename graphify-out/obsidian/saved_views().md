---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1389"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Expected_Geometry_Data
---

# saved_views()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1389](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1389)

```python
    # --- saved views: a part that a view shows is not a part placed in an assembly ---------------
    def saved_views(w, shape):
        # As CAD systems write them beside dimensions and notes: a draughting model whose items
        # are a camera and a mapped item that shows the part's shape. In the first view the map
        # starts at the camera, in the second at a placement. Neither is a placement of a part.
        origin = w.placement((0.0, 0.0, 0.0), Z, X)
        frame = w.add("PLANAR_BOX('view',100.,100.,#%d)" % origin)
        volume = w.add("VIEW_VOLUME(.PARALLEL.,#%d,500.,0.,.F.,0.,.F.,.F.,#%d)"
                       % (w.point((0.0, 0.0, 0.0)), frame))
        for k, from_camera in enumerate((True, False)):
            camera = w.add("CAMERA_MODEL_D3('view %d',#%d,#%d)" % (k + 1, origin, volume))
            start = camera if from_camera else w.placement((5.0, 6.0, 7.0), X, Y)
            source = w.add("REPRESENTATION_MAP(#%d,#%d)" % (start, shape.rep))
            item = w.add("MAPPED_ITEM('',#%d,#%d)" % (source, w.placement((1.0, 2.0, 3.0), Z, X)))
            w.add("(CHARACTERIZED_OBJECT(*,*)CHARACTERIZED_REPRESENTATION()DRAUGHTING_MODEL()"
                  "REPRESENTATION('view %d',(#%d,#%d),#%d))" % (k + 1, camera, item, shape.ctx))
```
<!-- context:end -->

## Connections
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/INFERRED #community/Expected_Geometry_Data