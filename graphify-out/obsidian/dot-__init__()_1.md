---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Generator Geometry"
location: "L105"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# .__init__()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:105](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:105)

```python
    def __init__(self, kind, o, axis, ref, params=()):
        self.kind, self.o, self.axis, self.ref = kind, o, axis, ref
        self.params = tuple(float(p) for p in params)
        self.written = None
        self.omit = ''
        if kind == 'line':
            self.frame = (o, unit(axis), None, None)
        else:
            self.frame = make_frame(o, axis, ref)
```
<!-- context:end -->

## Connections
- [[Geo]] - `method` [EXTRACTED]
- [[make_frame()]] - `calls` [EXTRACTED]
- [[unit()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry