---
source_file: "tools/gen_step_fixtures.py"
type: "code"
community: "Fixture Part Writers"
location: "L1358"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# extrusion()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[gen_step_fixtures.py]] · [tools/gen_step_fixtures.py:1358](vscode://file/C:/Users/3agamawy/fieldgeom/tools/gen_step_fixtures.py:1358)

```python
    def extrusion(w, k):
        circ = w.add("CIRCLE('',#%d,%s)" % (w.placement((30.0, 0.0, 0.0), Z, X, k), real(6.0 / k)))
        vec = w.add("VECTOR('',#%d,1.)" % w.direction(Z))
        return w.add("SURFACE_OF_LINEAR_EXTRUSION('',#%d,#%d)" % (circ, vec)), 'extrusion'
```
<!-- context:end -->

## Connections
- [[real()]] - `calls` [EXTRACTED]
- [[write_parts()_1]] - `indirect_call` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers