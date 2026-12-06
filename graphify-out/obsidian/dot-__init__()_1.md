---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Solid Builders"
location: "L218"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# .__init__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:218](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:218)

```python
    def __init__(self, name, twin):
        self.name, self.twin = name, twin
        self.verts, self.curves, self.surfs = [], [], []
        self.edges = []   # [curve, v0, v1, same_sense]
        self.faces = []   # [surface, same_sense, loops]; a loop: [(edge, forward)...] or ('v', vertex)
        self.shells = []  # (faces, is_void). Empty: one outer shell with every face
        self.wrap = {}    # edge -> how its curve is wrapped in the file
        self.bound_reversed = set()  # (face, loop): written the other way round with orientation .F.
        self.dangling_face = None    # this face's surface reference is written as #99999
        self.tips = []    # points a face reaches with no vertex or edge there: they count for the box
```
<!-- context:end -->

## Connections
- [[Solid_2]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders