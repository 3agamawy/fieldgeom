---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1185"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# pcurve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1185](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1185)

```python
    def pcurve(surface):
        ctx = w.add("(GEOMETRIC_REPRESENTATION_CONTEXT(2)PARAMETRIC_REPRESENTATION_CONTEXT()"
                    "REPRESENTATION_CONTEXT('2D SPACE',''))")
        p2 = w.add("CARTESIAN_POINT('',(0.,0.))")
        v2 = w.add("VECTOR('',#%d,1.)" % w.add("DIRECTION('',(1.,0.))"))
        ln = w.add("LINE('',#%d,#%d)" % (p2, v2))
        rep = w.add("DEFINITIONAL_REPRESENTATION('',(#%d),#%d)" % (ln, ctx))
        return w.add("PCURVE('',#%d,#%d)" % (surface, rep))
```
<!-- context:end -->

## Connections
- [[emit_solid()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data