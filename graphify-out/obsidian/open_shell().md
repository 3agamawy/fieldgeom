---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Shell Emission"
location: "L1288"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Shell_Emission
---

# open_shell()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1288](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1288)

```python
    def open_shell(w, shape):
        # Five faces of a second box as a surface model, tied to the same product.
        _, xp = emit_solid(w, box_solid('open', (50.0, 0.0, 0.0), (60.0, 10.0, 10.0)), shape.u)
        del w.items[-2:]  # its closed shell and its solid: only the faces are wanted here
        faces = [xp['ids']['face'][f] for f in range(5)]
        sh = w.add("OPEN_SHELL('',(%s))" % ','.join('#%d' % f for f in faces))
        model = w.add("SHELL_BASED_SURFACE_MODEL('',(#%d))" % sh)
        rep = w.add("MANIFOLD_SURFACE_SHAPE_REPRESENTATION('',(#%d),#%d)" % (model, shape.ctx))
        w.add("SHAPE_REPRESENTATION_RELATIONSHIP('','',#%d,#%d)" % (shape.rep, rep))
        return rep
```
<!-- context:end -->

## Connections
- [[box_solid()]] - `calls` [EXTRACTED]
- [[emit_solid()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Shell_Emission