---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L780"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# frame_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:780](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:780)

```python
    def frame_of(g):
        axis = Z if g.omit == 'both' else g.axis
        ref = X if g.omit in ('both', 'ref') else g.ref
        return make_frame(conv(g.o), axis, ref)
```
<!-- context:end -->

## Connections
- [[emit_solid()]] - `contains` [EXTRACTED]
- [[make_frame()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry