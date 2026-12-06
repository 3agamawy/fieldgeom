---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L1001"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .__init__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1001](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1001)

```python
    def __init__(self, w, name, u, solids=(), indirect=False, uncertainty=1e-6):
        self.w, self.name, self.u = w, name, u
        self.pd, self.pds = w.product(name)
        self.ctx = w.context(u, uncertainty)
        self.origin = w.placement((0.0, 0.0, 0.0), Z, X)
        self.items = [self.origin]
        self.rep = w.reserve()
        w.add("SHAPE_DEFINITION_REPRESENTATION(#%d,#%d)" % (self.pds, self.rep))
        self.solids = []
        self.extra_absr_items = []
        self.absr = None
        self.indirect = indirect
        self.stated = uncertainty * u.len
        for s in solids:
            self.solids.append(emit_solid(w, s, u))
        if solids and indirect:
            self.absr = w.reserve()
            w.add("SHAPE_REPRESENTATION_RELATIONSHIP('','',#%d,#%d)" % (self.rep, self.absr))
```
<!-- context:end -->

## Connections
- [[Shape_2]] - `method` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data