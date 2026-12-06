---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Expected Geometry Data"
location: "L998"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# Shape

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:998](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:998)

```python
class Shape:
    """A product with a shape: its representation and what is placed in it."""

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

    def close(self):
        w = self.w
        solid_refs = [sid for (sid, _) in self.solids] + self.extra_absr_items
        refs = lambda ids: ','.join('#%d' % i for i in ids)
        if self.absr is not None:
            w.set(self.rep, "SHAPE_REPRESENTATION('',(%s),#%d)" % (refs(self.items), self.ctx))
            w.set(self.absr, "ADVANCED_BREP_SHAPE_REPRESENTATION('',(%s),#%d)" %
                  (refs(solid_refs), self.ctx))
        elif self.solids:
            w.set(self.rep, "ADVANCED_BREP_SHAPE_REPRESENTATION('',(%s),#%d)" %
                  (refs(self.items + solid_refs), self.ctx))
        else:
            w.set(self.rep, "SHAPE_REPRESENTATION('',(%s),#%d)" % (refs(self.items), self.ctx))

    def expected_part(self, measured=-1.0):
        return dict(name=self.name, length=self.u.len, angle=self.u.ang, stated=self.stated,
                    measured=measured, solids=[xp for (_, xp) in self.solids])
```
<!-- context:end -->

## Connections
- [[dot-__init__()_5]] - `method` [EXTRACTED]
- [[dot-close()_1]] - `method` [EXTRACTED]
- [[dot-expected_part()]] - `method` [EXTRACTED]
- [[A product with a shape its representation and what is placed in it.]] - `rationale_for` [EXTRACTED]
- [[gen_step_fixtures.py]] - `contains` [EXTRACTED]
- [[single()]] - `calls` [EXTRACTED]
- [[single_unbalanced()]] - `calls` [EXTRACTED]
- [[write_assembly()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data