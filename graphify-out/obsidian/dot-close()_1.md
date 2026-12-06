---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L1003"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Part_Writers
---

# .close()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1003](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1003)

```python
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
```
<!-- context:end -->

## Connections
- [[Shape_1]] - `method` [EXTRACTED]
- [[single()]] - `calls` [INFERRED]
- [[single_unbalanced()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Part_Writers